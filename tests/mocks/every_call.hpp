// SPDX-License-Identifier: Apache-2.0
/** @file every_call.hpp @brief What the generated tests need: headers, and samples of parameters. */
#pragma once

// The same headers in the same order as the mocks have them, for the same functions and types.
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

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <string>
#include <type_traits>

#include "syscall_mocks.hpp"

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
using key_serial_t = std::int32_t;

/// Longs as wide as a register, as syscall() takes them.
constexpr std::size_t longs(unsigned long bits) {
    return (bits + 8 * sizeof(long) - 1) / (8 * sizeof(long));
}

/** @brief An address for calls that give one. */
inline void* somewhere() {
    static int place = 0;
    return &place;
}
/** @brief A function for calls that take one. */
inline void nothing() {}

/** @brief A number as a parameter's type: an enumeration, or timer_t, which is a pointer. */
template <typename T>
T number(long value) {
    if constexpr (std::is_pointer_v<T>) {
        return reinterpret_cast<T>(value);
    } else {
        return static_cast<T>(value);
    }
}
/** @brief A value as CppUMock takes it: no enumeration. */
template <typename T>
auto expected(T value) {
    if constexpr (std::is_enum_v<T>) {
        return static_cast<int>(value);
    } else {
        return value;
    }
}

/** @brief Memory that a pointer points to: what a call finds there, and what it is to write. */
class Sample {
public:
    /// How much is written: as much as the smallest thing any call writes.
    static constexpr std::size_t size = 4;

    /** @brief Fills it so that no two samples of a test are the same. */
    explicit Sample(int seed) {
        for (std::size_t at = 0; at < place_.size(); ++at) {
            place_[at] = static_cast<unsigned char>(seed + 7 * static_cast<int>(at));
        }
        before_ = place_;
        std::memset(after_.data(), seed + 100, after_.size());
    }
    /** @brief The pointer that the call gets. */
    template <typename T>
    T as() {
        return static_cast<T>(static_cast<void*>(place_.data()));
    }
    void* place() { return place_.data(); }
    /** @brief What the call must find. */
    [[nodiscard]] const unsigned char* before() const { return before_.data(); }
    /** @brief What the call is to write. */
    [[nodiscard]] const void* after() const { return after_.data(); }
    /** @brief Fails the test unless that was written. */
    void check_written() const { MEMCMP_EQUAL(after_.data(), place_.data(), size); }
    /** @brief Makes it a thing that begins with its own size. Gives that size. */
    std::size_t sized(std::uint32_t bytes) {
        std::memcpy(place_.data(), &bytes, sizeof(bytes));
        std::memcpy(before_.data(), &bytes, sizeof(bytes));
        return bytes;
    }

private:
    alignas(16) std::array<unsigned char, 4096> place_{};
    std::array<unsigned char, 4096> before_{};
    std::array<unsigned char, size> after_{};
};

/** @brief A list of texts, and another one with the same texts elsewhere. */
class List {
public:
    List(const char* one, const char* two)
        : texts_{one, two}, list_{texts_[0].data(), texts_[1].data(), nullptr} {}
    template <typename T>
    [[nodiscard]] T as() const {
        return const_cast<T>(list_.data());
    }
    [[nodiscard]] const void* same() const {
        static const std::array<const char*, 3> others{"one", "two", nullptr};
        return others.data();
    }

private:
    std::array<std::string, 2> texts_;
    std::array<char*, 3> list_;
};
