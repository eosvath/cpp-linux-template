// SPDX-License-Identifier: Apache-2.0
/**
 * @file syscall_mocks.cpp
 * @brief Implementation of syscall_mocks.hpp: what the mocks share, and those whose parameters
 *        depend on each other. The others are made from syscalls.def, see generated/.
 */
#include "syscall_mocks.hpp"

// The headers of all calls. The order matters to some of them.
// clang-format off
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <grp.h>
#include <mqueue.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <utime.h>
#include <sys/acct.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <sys/fanotify.h>
#include <sys/file.h>
#include <sys/fsuid.h>
#include <sys/inotify.h>
#include <sys/ioctl.h>
#include <sys/ipc.h>
#include <sys/klog.h>
#include <sys/mman.h>
#include <sys/mount.h>
#include <sys/msg.h>
#include <sys/personality.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/quota.h>
#include <sys/random.h>
#include <sys/reboot.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/sem.h>
#include <sys/sendfile.h>
#include <sys/shm.h>
#include <sys/signalfd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/swap.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <sys/time.h>
#include <sys/timerfd.h>
#include <sys/times.h>
#include <sys/timex.h>
#include <sys/uio.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <sys/xattr.h>
#if __has_include(<sys/pidfd.h>)
extern "C" {  // which this header of libc forgets
#include <sys/pidfd.h>
}
#endif
#if defined(__x86_64__) || defined(__i386__)
#include <sys/io.h>
#endif
#include <linux/aio_abi.h>
#include <linux/bpf.h>
#include <linux/capability.h>
#include <linux/futex.h>
#include <linux/io_uring.h>
#include <linux/kexec.h>
#include <linux/landlock.h>
#include <linux/perf_event.h>
// clang-format on

#include <algorithm>
#include <array>
#include <cerrno>
#include <climits>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <type_traits>

// Types of parameters that no header may be asked for here: theirs clash with libc's, or are too
// new. The mocks only hand on where they are.
struct cachestat;
struct cachestat_range;
struct clone_args;
struct file_attr;
struct linux_dirent;
struct lsm_ctx;
struct mnt_id_req;
struct ns_id_req;
struct rseq;
struct statmount;
struct user_desc;
struct xattr_args;
struct __aio_sigset;
using key_serial_t = std::int32_t;  // as libkeyutils has it

namespace {

constexpr std::string_view known_calls[] = {
#include "generated/names.inc"
};

// Nothing here may need a constructor to have run, or memory: the calls also
// come before main(), after it, and from within malloc().
constexpr std::size_t most = 32;
thread_local constinit std::array<std::string_view, most> mocked{};

bool is_mocked(std::string_view name) {
    return !mocked.front().empty() && std::ranges::find(mocked, name) != mocked.end();
}

// --- Handing parameters to CppUMock ---------------------------------------------------------

/// CppUMock knows numbers, and no enumerations.
template <typename T>
auto plain(T value) {
    if constexpr (std::is_enum_v<T>) {
        return static_cast<int>(value);
    } else {
        return value;
    }
}
const unsigned char* bytes(const volatile void* memory) {
    return static_cast<const unsigned char*>(const_cast<const void*>(memory));
}
/// CppUMock tells apart what may be changed there and what may not, as the call's definition does.
template <typename T>
auto address(T* pointer) {
    if constexpr (std::is_const_v<T>) {
        return static_cast<const void*>(pointer);
    } else {
        return static_cast<void*>(pointer);
    }
}
template <typename T>
void* output(T* pointer) {
    return const_cast<void*>(static_cast<const void*>(pointer));
}
template <typename T>
auto function(T pointer) {
    return reinterpret_cast<void (*)()>(pointer);
}

/// The size of the one thing a pointer points to.
template <typename T>
constexpr std::size_t size_of(const T*) {
    return sizeof(T);
}
/// libc's type has room for 1024 signals. The kernel reads no more than those there are.
template <>
[[maybe_unused]] constexpr std::size_t size_of(const sigset_t*) {
    return _NSIG / 8;
}
/// The size of a thing that begins with it, as the newer calls' structures do.
[[maybe_unused]] std::size_t size_in(const void* thing) {
    std::uint32_t size = 0;
    std::memcpy(&size, thing, sizeof(size));
    return size;
}
/// How many longs have a set of so many bits.
[[maybe_unused]] constexpr std::size_t longs(unsigned long bits) {
    constexpr std::size_t each = sizeof(long) * CHAR_BIT;
    return (bits + each - 1) / each;
}

/// Compares lists of texts that end with a null pointer, such as execve() takes.
class SameTexts : public MockNamedValueComparator {
public:
    bool isEqual(const void* one, const void* two) override {
        const auto* left = static_cast<const char* const*>(one);
        const auto* right = static_cast<const char* const*>(two);
        if (left == nullptr || right == nullptr) {
            return left == right;
        }
        for (; *left != nullptr && *right != nullptr; ++left, ++right) {
            if (std::strcmp(*left, *right) != 0) {
                return false;
            }
        }
        return *left == *right;
    }
    SimpleString valueToString(const void* list) override {
        SimpleString text("{");
        for (const auto* one = static_cast<const char* const*>(list); one && *one; ++one) {
            text += StringFromFormat("%s\"%s\"", one == list ? "" : ", ", *one);
        }
        return text + "}";
    }
};

// --- Making a call's result of CppUMock's answer -----------------------------------------------

/// What the kernel answers: a result, or a negative error number.
long kernels(MockActualCall& call) {
    if (!call.hasReturnValue()) {
        return 0;
    }
    MockNamedValue value = call.returnValue();
    const SimpleString type = value.getType();
    if (type == "void*") {
        return reinterpret_cast<long>(value.getPointerValue());
    }
    if (type == "void (*)()") {
        return reinterpret_cast<long>(value.getFunctionPointerValue());
    }
    if (type == "unsigned long int") {
        return static_cast<long>(value.getUnsignedLongIntValue());
    }
    return value.getLongIntValue();
}
constexpr bool is_error(long answer) {
    return answer < 0 && answer >= -4095;
}

/// The result as libc gives it: with an error, -1 or what else a pointer is then, and `errno`.
template <typename T, long on_failure = -1L>
[[maybe_unused]] T answer(MockActualCall& call) {
    if constexpr (!std::is_void_v<T>) {
        long result = kernels(call);
        // A call whose result has no sign cannot fail, and may well answer 0xffffffff.
        if (is_error(result) && !std::is_unsigned_v<T>) {
            errno = static_cast<int>(-result);
            result = on_failure;
        }
        if constexpr (std::is_pointer_v<T>) {
            return reinterpret_cast<T>(result);
        } else {
            return static_cast<T>(result);
        }
    }
}
/// For a pointer that is null on failure.
template <typename T, std::nullptr_t>
T answer(MockActualCall& call) {
    return answer<T, 0L>(call);
}
/// For those that give the error itself, and leave `errno` alone.
int error_of(MockActualCall& call) {
    const long result = kernels(call);
    return static_cast<int>(is_error(result) ? -result : result);
}
/// For getpriority() and nice(): a negative niceness is no error, so the kernel answers 1 to 40.
int niceness(MockActualCall& call) {
    const long result = kernels(call);
    if (is_error(result)) {
        errno = static_cast<int>(-result);
        return -1;
    }
    return static_cast<int>(20 - result);
}
/// For those that do not return: the test is over, and has not failed by that.
[[noreturn]] long end_test(MockActualCall&) {
    // By a jump and not by an exception, see JumpingReporter.
    UtestShell::getCurrent()->exitTest(TestTerminatorWithoutExceptions());
    __builtin_unreachable();
}

/// Ends a failed test by a jump. CppUMock would throw, and may not: the system's header promises
/// that most of these calls never do, so that the exception would end the whole program.
class JumpingReporter : public MockFailureReporter {
public:
    void failTest(const MockFailure& failure) override {
        if (!getTestToFail()->hasFailed()) {
            getTestToFail()->failWith(failure, TestTerminatorWithoutExceptions());
        }
    }
};

/// Whether a function of the system's headers is declared never to throw.
template <typename T>
constexpr bool never_throws = false;
template <typename R, typename... Args>
constexpr bool never_throws<R(Args...) noexcept> = true;
template <typename R, typename... Args>
constexpr bool never_throws<R(Args..., ...) noexcept> = true;

}  // namespace

void mock_calls(std::initializer_list<std::string_view> names) {
    static JumpingReporter reporter;
    static SameTexts texts;
    unmock_calls();
    mock().setMockFailureStandardReporter(&reporter);
    mock().installComparator("char *const []", texts);
    CHECK_TRUE_TEXT(names.size() <= most, "too many calls to mock at once");
    for (const auto name : names) {
        if (std::ranges::find(known_calls, name) == std::end(known_calls)) {
            FAIL(StringFromFormat("there is no system call %.*s to mock",
                                  static_cast<int>(name.size()), name.data())
                     .asCharString());
        }
    }
    std::ranges::copy(names, mocked.begin());
}
void unmock_calls() {
    mocked.fill({});
}

/// Declares `__real_X`, which the linker makes the real X, and `__wrap_X`, both with the type that
/// the system's header gives X: a definition below with any other parameter does not compile.
#define WRAPPED(name)                          \
    extern "C" decltype(::name) __real_##name; \
    extern "C" decltype(::name) __wrap_##name
/// As the system's header has it, for the definition.
#define QUIET(name) noexcept(never_throws<decltype(::name)>)
/// Another name of a function whose parameters are the same, or begin with the same.
#define SAME(other, name) \
    extern "C" void __wrap_##other() __attribute__((alias("__wrap_" #name), nothrow))

#pragma GCC diagnostic push
#ifdef __clang__
// ptrace() has an enumeration before its "...", and the system's header is what says so.
#pragma GCC diagnostic ignored "-Wvarargs"
#else
// The other names are aliases of functions with parameters, and are only ever called as such.
#pragma GCC diagnostic ignored "-Wattribute-alias"
#pragma GCC diagnostic ignored "-Wignored-attributes"
#pragma GCC diagnostic ignored "-Wmissing-attributes"
// mlock() and its like take the address of memory that may well hold nothing yet.
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif

// NOLINTBEGIN(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp): the linker wants these names.

// --- Calls with "..." in their definition ------------------------------------------------------
// What follows is only there when another parameter says so. It is handed on when it is there, and
// fetched as a pointer or long: libc and the kernel do the same.

namespace {
bool makes_a_file(int flags) {
    return (flags & O_CREAT) != 0 || (flags & O_TMPFILE) == O_TMPFILE;
}
MockActualCall& call_open(const char* path, int flags, mode_t mode) {
    auto& call =
        mock().actualCall("open").withParameter("path", path).withParameter("flags", flags);
    return makes_a_file(flags) ? call.withParameter("mode", mode) : call;
}
MockActualCall& call_openat(int dirfd, const char* path, int flags, mode_t mode) {
    auto& call = mock()
                     .actualCall("openat")
                     .withParameter("dirfd", dirfd)
                     .withParameter("path", path)
                     .withParameter("flags", flags);
    return makes_a_file(flags) ? call.withParameter("mode", mode) : call;
}
MockActualCall& call_mq_open(const char* name, int oflag, mode_t mode, const mq_attr* attr) {
    auto& call =
        mock().actualCall("mq_open").withParameter("name", name).withParameter("oflag", oflag);
    return (oflag & O_CREAT) == 0
               ? call
               : call.withParameter("mode", mode)
                     .withParameter("attr", bytes(attr), attr == nullptr ? 0 : sizeof(*attr));
}
/// `arg` is nothing, a number, a lock that is read, one that is also written, or an address.
MockActualCall& call_fcntl(int fd, int op, void* arg) {
    auto& call = mock().actualCall("fcntl").withParameter("fd", fd).withParameter("op", op);
    switch (op) {
        case F_GETFD:
        case F_GETFL:
        case F_GETOWN:
        case F_GETSIG:
        case F_GETLEASE:
        case F_GETPIPE_SZ:
        case F_GET_SEALS:
            return call;
        case F_SETLK:
        case F_SETLKW:
        case F_OFD_SETLK:
        case F_OFD_SETLKW:
            return call.withParameter("arg", bytes(arg), sizeof(struct flock));
        case F_GETLK:
        case F_OFD_GETLK:
            return call.withParameter("arg", bytes(arg), sizeof(struct flock))
                .withOutputParameter("arg", arg);
        case F_SETOWN_EX:
            return call.withParameter("arg", bytes(arg), sizeof(f_owner_ex));
        case F_SET_RW_HINT:
        case F_SET_FILE_RW_HINT:
            return call.withParameter("arg", bytes(arg), sizeof(std::uint64_t));
        case F_GETOWN_EX:
        case F_GET_RW_HINT:
        case F_GET_FILE_RW_HINT:
            return call.withOutputParameter("arg", arg);
        default:
            return call.withParameter("arg", static_cast<int>(reinterpret_cast<long>(arg)));
    }
}
MockActualCall& call_ioctl(int fd, unsigned long op, void* argp) {
    return mock()
        .actualCall("ioctl")
        .withParameter("fd", fd)
        .withParameter("op", op)
        .withParameter("argp", argp)
        .withOutputParameter("argp", argp);
}
MockActualCall& call_prctl(int op, const std::array<unsigned long, 4>& arg) {
    return mock()
        .actualCall("prctl")
        .withParameter("op", op)
        .withParameter("arg2", arg[0])
        .withParameter("arg3", arg[1])
        .withParameter("arg4", arg[2])
        .withParameter("arg5", arg[3]);
}
MockActualCall& call_mremap(void* old_address, size_t old_size, size_t new_size, int flags,
                            void* new_address) {
    auto& call = mock()
                     .actualCall("mremap")
                     .withParameter("old_address", old_address)
                     .withParameter("old_size", old_size)
                     .withParameter("new_size", new_size)
                     .withParameter("flags", flags);
    return (flags & MREMAP_FIXED) == 0 ? call : call.withParameter("new_address", new_address);
}
/// `arg` is `union semun`, which programs define themselves: a number, or an address.
MockActualCall& call_semctl(int semid, int semnum, int op, void* arg) {
    auto& call = mock()
                     .actualCall("semctl")
                     .withParameter("semid", semid)
                     .withParameter("semnum", semnum)
                     .withParameter("op", op);
    switch (op) {
        case IPC_RMID:
        case GETVAL:
        case GETPID:
        case GETNCNT:
        case GETZCNT:
            return call;
        case SETVAL:
            return call.withParameter("arg", static_cast<int>(reinterpret_cast<long>(arg)));
        default:
            return call.withParameter("arg", arg).withOutputParameter("arg", arg);
    }
}
MockActualCall& call_ptrace(int op, pid_t pid, void* addr, void* data) {
    return mock()
        .actualCall("ptrace")
        .withParameter("op", op)
        .withParameter("pid", pid)
        .withParameter("addr", addr)
        .withParameter("data", data)
        .withOutputParameter("data", data);
}
}  // namespace

WRAPPED(open);
int __wrap_open(const char* path, int flags, ...) QUIET(open) {
    va_list more;
    va_start(more, flags);
    const mode_t mode = makes_a_file(flags) ? va_arg(more, mode_t) : 0;
    va_end(more);
    return is_mocked("open") ? answer<int>(call_open(path, flags, mode))
                             : __real_open(path, flags, mode);
}
WRAPPED(openat);
int __wrap_openat(int dirfd, const char* path, int flags, ...) QUIET(openat) {
    va_list more;
    va_start(more, flags);
    const mode_t mode = makes_a_file(flags) ? va_arg(more, mode_t) : 0;
    va_end(more);
    return is_mocked("openat") ? answer<int>(call_openat(dirfd, path, flags, mode))
                               : __real_openat(dirfd, path, flags, mode);
}
WRAPPED(mq_open);
mqd_t __wrap_mq_open(const char* name, int oflag, ...) QUIET(mq_open) {
    mode_t mode = 0;
    mq_attr* attr = nullptr;
    if ((oflag & O_CREAT) != 0) {
        va_list more;
        va_start(more, oflag);
        mode = va_arg(more, mode_t);
        attr = va_arg(more, mq_attr*);
        va_end(more);
    }
    return is_mocked("mq_open") ? answer<mqd_t>(call_mq_open(name, oflag, mode, attr))
                                : __real_mq_open(name, oflag, mode, attr);
}
WRAPPED(fcntl);
int __wrap_fcntl(int fd, int op, ...) QUIET(fcntl) {
    va_list more;
    va_start(more, op);
    void* arg = va_arg(more, void*);
    va_end(more);
    return is_mocked("fcntl") ? answer<int>(call_fcntl(fd, op, arg)) : __real_fcntl(fd, op, arg);
}
WRAPPED(ioctl);
int __wrap_ioctl(int fd, unsigned long op, ...) QUIET(ioctl) {
    va_list more;
    va_start(more, op);
    void* argp = va_arg(more, void*);
    va_end(more);
    return is_mocked("ioctl") ? answer<int>(call_ioctl(fd, op, argp)) : __real_ioctl(fd, op, argp);
}
WRAPPED(prctl);
int __wrap_prctl(int op, ...) QUIET(prctl) {
    std::array<unsigned long, 4> arg{};
    va_list more;
    va_start(more, op);
    for (auto& one : arg) {
        one = va_arg(more, unsigned long);
    }
    va_end(more);
    return is_mocked("prctl") ? answer<int>(call_prctl(op, arg))
                              : __real_prctl(op, arg[0], arg[1], arg[2], arg[3]);
}
WRAPPED(mremap);
void* __wrap_mremap(void* old_address, size_t old_size, size_t new_size, int flags, ...)
    QUIET(mremap) {
    va_list more;
    va_start(more, flags);
    void* new_address = (flags & MREMAP_FIXED) != 0 ? va_arg(more, void*) : nullptr;
    va_end(more);
    return is_mocked("mremap")
               ? answer<void*>(call_mremap(old_address, old_size, new_size, flags, new_address))
               : __real_mremap(old_address, old_size, new_size, flags, new_address);
}
WRAPPED(semctl);
int __wrap_semctl(int semid, int semnum, int op, ...) QUIET(semctl) {
    va_list more;
    va_start(more, op);
    void* arg = va_arg(more, void*);
    va_end(more);
    return is_mocked("semctl") ? answer<int>(call_semctl(semid, semnum, op, arg))
                               : __real_semctl(semid, semnum, op, arg);
}
WRAPPED(ptrace);
long __wrap_ptrace(__ptrace_request op, ...) QUIET(ptrace) {
    va_list more;
    va_start(more, op);
    const pid_t pid = va_arg(more, pid_t);
    void* addr = va_arg(more, void*);
    void* data = va_arg(more, void*);
    va_end(more);
    return is_mocked("ptrace") ? answer<long>(call_ptrace(op, pid, addr, data))
                               : __real_ptrace(op, pid, addr, data);
}
WRAPPED(clone);
int __wrap_clone(int (*fn)(void*), void* stack, int flags, void* arg, ...) QUIET(clone) {
    va_list more;
    va_start(more, arg);
    void* parent_tid = va_arg(more, void*);
    void* tls = va_arg(more, void*);
    void* child_tid = va_arg(more, void*);
    va_end(more);
    if (!is_mocked("clone")) {
        return __real_clone(fn, stack, flags, arg, parent_tid, tls, child_tid);
    }
    return answer<int>(mock()
                           .actualCall("clone")
                           .withParameter("fn", function(fn))
                           .withParameter("stack", stack)
                           .withParameter("flags", flags)
                           .withParameter("arg", arg)
                           .withParameter("parent_tid", parent_tid)
                           .withParameter("tls", tls)
                           .withParameter("child_tid", child_tid));
}

/// The real vfork() returns twice into the frame that called it, which here would be gone. fork()
/// does what every correct program can expect of it.
extern "C" decltype(::vfork) __wrap_vfork;
extern "C" decltype(::fork) __real_fork;
pid_t __wrap_vfork() QUIET(vfork) {
    return is_mocked("vfork") ? answer<pid_t>(mock().actualCall("vfork")) : __real_fork();
}

// --- All others that libc has a function for ----------------------------------------------------

#include "generated/functions.inc"

// These two have the size that _FORTIFY_SOURCE adds in the middle.
extern "C" ssize_t __wrap___recv_chk(int sockfd, void* buf, size_t size, size_t, int flags) {
    return __wrap_recv(sockfd, buf, size, flags);
}
extern "C" ssize_t __wrap___recvfrom_chk(int sockfd, void* buf, size_t size, size_t, int flags,
                                         sockaddr* src_addr, socklen_t* addrlen) {
    return __wrap_recvfrom(sockfd, buf, size, flags, src_addr, addrlen);
}

// --- Those behind syscall() ----------------------------------------------------------------------

namespace {
/// One of the six longs that syscall() has, as whatever the call takes there.
struct Argument {
    long value = 0;
    template <typename T>
    operator T()
        const {  // NOLINT(google-explicit-constructor): so that the table below stays readable
        if constexpr (std::is_pointer_v<T>) {
            return reinterpret_cast<T>(value);
        } else {
            return static_cast<T>(value);
        }
    }
};
using Arguments = std::array<Argument, 6>;

/// The name and the mock of one number.
struct Numbered {
    long number;
    std::string_view name;
    long (*call)(const Arguments& arguments);
};

#include "generated/syscalls.inc"
}  // namespace

WRAPPED(syscall);
long __wrap_syscall(long number, ...) QUIET(syscall) {
    Arguments a;
    va_list more;
    va_start(more, number);
    for (auto& one : a) {
        one.value = va_arg(more, long);
    }
    va_end(more);
    if (!mocked.front().empty()) {
        const auto* known = std::ranges::find(numbered, number, &Numbered::number);
        if (known != std::end(numbered) && is_mocked(known->name)) {
            return known->call(a);
        }
        if (is_mocked("syscall")) {
            return answer<long>(mock()
                                    .actualCall("syscall")
                                    .withParameter("number", number)
                                    .withParameter("arg1", a[0].value)
                                    .withParameter("arg2", a[1].value)
                                    .withParameter("arg3", a[2].value)
                                    .withParameter("arg4", a[3].value)
                                    .withParameter("arg5", a[4].value)
                                    .withParameter("arg6", a[5].value));
        }
    }
    return __real_syscall(number, a[0].value, a[1].value, a[2].value, a[3].value, a[4].value,
                          a[5].value);
}

// NOLINTEND(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)
#pragma GCC diagnostic pop
