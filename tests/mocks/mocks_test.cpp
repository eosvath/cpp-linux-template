// SPDX-License-Identifier: Apache-2.0
/**
 * @file mocks_test.cpp
 * @brief How the mocks behave: the calls whose parameters depend on each other, what reaches the
 *        system, and that a mistake in the code under test does fail its test.
 */
#include <functional>
#include <thread>

#include "every_call.hpp"

#include <CppUTest/TestTestingFixture.h>
#ifdef __SANITIZE_ADDRESS__
#include <sanitizer/lsan_interface.h>
#endif

// As a program that is built with _FORTIFY_SOURCE calls them. libc declares them only then.
extern "C" {
ssize_t __read_chk(int fd, void* buf, size_t count, size_t room);
ssize_t __recv_chk(int sockfd, void* buf, size_t size, size_t room, int flags);
ssize_t __recvfrom_chk(int sockfd, void* buf, size_t size, size_t room, int flags, sockaddr* addr,
                       socklen_t* addrlen);
int __open_2(const char* path, int flags);
}

TEST_GROUP_BASE(Mocks, WithMockedCalls) {
    // Numbers that no test program reaches: should a mock be missing, nothing real is hit.
    static constexpr int file = 9001;
};

// --- What follows a "..." ------------------------------------------------------------------------

TEST(Mocks, AModeIsThereWhenAFileMayBeMade) {
    mock_calls({"open", "openat"});
    mock()
        .expectOneCall("open")
        .withParameter("path", "/a")
        .withParameter("flags", O_RDONLY)
        .andReturnValue(file);
    LONGS_EQUAL(file, ::open("/a", O_RDONLY));
    mock()
        .expectOneCall("open")
        .withParameter("path", "/a")
        .withParameter("flags", O_CREAT)
        .withParameter("mode", 0640)
        .andReturnValue(-EMFILE);
    LONGS_EQUAL(-1, ::open("/a", O_CREAT, 0640));
    LONGS_EQUAL(EMFILE, errno);
    mock()
        .expectOneCall("openat")
        .withParameter("dirfd", 5)
        .withParameter("path", "a")
        .withParameter("flags", O_TMPFILE | O_RDWR)
        .withParameter("mode", 0600)
        .andReturnValue(file);
    LONGS_EQUAL(file, ::openat(5, "a", O_TMPFILE | O_RDWR, 0600));
}

TEST(Mocks, AQueueThatMayBeMadeHasAModeAndAttributes) {
    mock_calls({"mq_open"});
    const mq_attr& attr = kept(mq_attr{});
    mock()
        .expectOneCall("mq_open")
        .withParameter("name", "/q")
        .withParameter("oflag", O_CREAT)
        .withParameter("mode", 0600)
        .withParameter("attr", bytes_of(attr), sizeof(attr))
        .andReturnValue(file);
    mq_attr given{};
    LONGS_EQUAL(file, ::mq_open("/q", O_CREAT, 0600, &given));
    mock()
        .expectOneCall("mq_open")
        .withParameter("name", "/q")
        .withParameter("oflag", O_RDONLY)
        .andReturnValue(-ENOENT);
    LONGS_EQUAL(-1, ::mq_open("/q", O_RDONLY));
}

TEST(Mocks, FcntlTakesWhatItsOperationAsksFor) {
    mock_calls({"fcntl"});
    mock()
        .expectOneCall("fcntl")
        .withParameter("fd", file)
        .withParameter("op", F_GETFL)
        .andReturnValue(O_RDWR);
    LONGS_EQUAL(O_RDWR, ::fcntl(file, F_GETFL));
    mock()
        .expectOneCall("fcntl")
        .withParameter("fd", file)
        .withParameter("op", F_SETFD)
        .withParameter("arg", FD_CLOEXEC);
    LONGS_EQUAL(0, ::fcntl(file, F_SETFD, FD_CLOEXEC));

    struct flock wanted{};
    wanted.l_type = F_WRLCK;
    const struct flock& asked = kept(wanted);
    struct flock held{};
    held.l_type = F_RDLCK;
    const struct flock& answer = kept(held);
    mock()
        .expectOneCall("fcntl")
        .withParameter("fd", file)
        .withParameter("op", F_GETLK)
        .withParameter("arg", bytes_of(asked), sizeof(asked))
        .withOutputParameterReturning("arg", &answer, sizeof(answer));
    LONGS_EQUAL(0, ::fcntl(file, F_GETLK, &wanted));
    LONGS_EQUAL(F_RDLCK, wanted.l_type);

    f_owner_ex owner{.type = F_OWNER_PID, .pid = 7};
    mock()
        .expectOneCall("fcntl")
        .withParameter("fd", file)
        .withParameter("op", F_SETOWN_EX)
        .withParameter("arg", bytes_of(kept(owner)), sizeof(owner));
    LONGS_EQUAL(0, ::fcntl(file, F_SETOWN_EX, &owner));
}

TEST(Mocks, IoctlGivesAnAddressAndMayWriteThere) {
    mock_calls({"ioctl"});
    int waiting = 0;
    const int& answer = kept(42);
    mock()
        .expectOneCall("ioctl")
        .withParameter("fd", file)
        .withParameter("op", static_cast<unsigned long>(FIONREAD))
        .withParameter("argp", static_cast<void*>(&waiting))
        .withOutputParameterReturning("argp", &answer, sizeof(answer));
    LONGS_EQUAL(0, ::ioctl(file, FIONREAD, &waiting));
    LONGS_EQUAL(42, waiting);
}

TEST(Mocks, PrctlHasFourMoreNumbers) {
    mock_calls({"prctl"});
    mock()
        .expectOneCall("prctl")
        .withParameter("op", PR_SET_PDEATHSIG)
        .withParameter("arg2", 9)
        .withParameter("arg3", 0)
        .withParameter("arg4", 0)
        .withParameter("arg5", 1);
    LONGS_EQUAL(0, ::prctl(PR_SET_PDEATHSIG, 9UL, 0UL, 0UL, 1UL));
}

TEST(Mocks, MemoryMovesToAnAddressOnlyWhenThatIsAskedFor) {
    mock_calls({"mremap"});
    int one = 0, two = 0;
    mock()
        .expectOneCall("mremap")
        .withParameter("old_address", static_cast<void*>(&one))
        .withParameter("old_size", 1)
        .withParameter("new_size", 2)
        .withParameter("flags", MREMAP_MAYMOVE)
        .andReturnValue(-ENOMEM);
    POINTERS_EQUAL(MAP_FAILED, ::mremap(&one, 1, 2, MREMAP_MAYMOVE));
    LONGS_EQUAL(ENOMEM, errno);
    mock()
        .expectOneCall("mremap")
        .withParameter("new_address", static_cast<void*>(&two))
        .ignoreOtherParameters()
        .andReturnValue(static_cast<void*>(&two));
    POINTERS_EQUAL(&two, ::mremap(&one, 1, 2, MREMAP_MAYMOVE | MREMAP_FIXED, &two));
}

TEST(Mocks, ASemaphoreIsSetToANumberAndReadToAPlace) {
    mock_calls({"semctl"});
    mock()
        .expectOneCall("semctl")
        .withParameter("semid", 3)
        .withParameter("semnum", 1)
        .withParameter("op", SETVAL)
        .withParameter("arg", 5);
    LONGS_EQUAL(0, ::semctl(3, 1, SETVAL, 5));
    mock()
        .expectOneCall("semctl")
        .withParameter("op", GETVAL)
        .ignoreOtherParameters()
        .andReturnValue(5);
    LONGS_EQUAL(5, ::semctl(3, 1, GETVAL));
    semid_ds place{};
    mock()
        .expectOneCall("semctl")
        .withParameter("arg", static_cast<void*>(&place))
        .ignoreOtherParameters()
        .andReturnValue(-EIDRM);
    LONGS_EQUAL(-1, ::semctl(3, 0, IPC_STAT, &place));
}

TEST(Mocks, OtherProcessesAreTracedAndMade) {
    mock_calls({"ptrace", "clone", "vfork"});
    int place = 0;
    mock()
        .expectOneCall("ptrace")
        .withParameter("op", static_cast<int>(PTRACE_PEEKDATA))
        .withParameter("pid", 77)
        .withParameter("addr", static_cast<void*>(&place))
        .withParameter("data", static_cast<void*>(nullptr))
        .ignoreOtherParameters()
        .andReturnValue(0x1234567890L);
    LONGS_EQUAL(0x1234567890L, ::ptrace(PTRACE_PEEKDATA, 77, &place, nullptr));
    int (*const fn)(void*) = [](void*) { return 0; };
    mock()
        .expectOneCall("clone")
        .withParameter("fn", reinterpret_cast<void (*)()>(fn))
        .withParameter("flags", CLONE_VM)
        .withParameter("arg", static_cast<void*>(&place))
        .ignoreOtherParameters()
        .andReturnValue(-EAGAIN);
    LONGS_EQUAL(-1, ::clone(fn, &place, CLONE_VM, &place, nullptr, nullptr, nullptr));
    LONGS_EQUAL(EAGAIN, errno);
    mock().expectOneCall("vfork").andReturnValue(78);
    LONGS_EQUAL(78, ::vfork());
}

// --- syscall() ------------------------------------------------------------------------------------

TEST(Mocks, ANumberNobodyKnowsIsMockedAsSyscallItself) {
    mock_calls({"syscall"});
    mock()
        .expectOneCall("syscall")
        .withParameter("number", 5000L)
        .withParameter("arg1", 1L)
        .withParameter("arg2", 2L)
        .withParameter("arg3", 3L)
        .withParameter("arg4", 4L)
        .withParameter("arg5", 5L)
        .withParameter("arg6", 6L)
        .andReturnValue(-ENOSYS);
    LONGS_EQUAL(-1, ::syscall(5000L, 1L, 2L, 3L, 4L, 5L, 6L));
    LONGS_EQUAL(ENOSYS, errno);
}

TEST(Mocks, OneNameStandsForTheFunctionAndForTheNumber) {
    mock_calls({"getpid"});
    mock().expectNCalls(2, "getpid").andReturnValue(7);
    LONGS_EQUAL(7, ::getpid());
    LONGS_EQUAL(7, ::syscall(SYS_getpid));
}

// --- Other names ----------------------------------------------------------------------------------

TEST(Mocks, FortifiedNamesAndThoseWithLargeOffsetsAreTheSameCalls) {
    mock_calls({"read", "recv", "recvfrom", "open", "lseek"});
    char place[4] = {};
    const auto& answer = kept(std::array<char, 4>{'a', 'b', 'c', 'd'});
    mock()
        .expectOneCall("read")
        .withParameter("fd", file)
        .withParameter("count", 4)
        .withOutputParameterReturning("buf", &answer, 4)
        .andReturnValue(4);
    LONGS_EQUAL(4, ::__read_chk(file, place, 4, sizeof(place)));
    MEMCMP_EQUAL("abcd", place, 4);
    mock()
        .expectOneCall("recv")
        .withParameter("size", 3)
        .withParameter("flags", MSG_PEEK)
        .ignoreOtherParameters()
        .andReturnValue(3);
    LONGS_EQUAL(3, ::__recv_chk(file, place, 3, sizeof(place), MSG_PEEK));
    mock()
        .expectOneCall("recvfrom")
        .withParameter("size", 3)
        .withParameter("flags", MSG_PEEK)
        .ignoreOtherParameters()
        .andReturnValue(-EINTR);
    LONGS_EQUAL(-1, ::__recvfrom_chk(file, place, 3, sizeof(place), MSG_PEEK, nullptr, nullptr));
    mock().expectOneCall("open").withParameter("path", "/a").withParameter("flags", O_RDONLY);
    LONGS_EQUAL(0, ::__open_2("/a", O_RDONLY));
    mock()
        .expectOneCall("lseek")
        .withParameter("offset", 1L << 40)
        .ignoreOtherParameters()
        .andReturnValue(1L << 40);
    LONGS_EQUAL(1L << 40, ::lseek64(file, 1L << 40, SEEK_SET));
}

// --- What reaches the system ------------------------------------------------------------------------

TEST(Mocks, WhatIsNotNamedReachesTheSystem) {
    mock_calls({"open"});
    LONGS_EQUAL(::syscall(SYS_getpid), ::getpid());
    int ends[2] = {};
    LONGS_EQUAL(0, ::pipe(ends));
    LONGS_EQUAL(3, ::write(ends[1], "abc", 3));
    char place[4] = {};
    LONGS_EQUAL(3, ::read(ends[0], place, sizeof(place)));
    STRCMP_EQUAL("abc", place);
    ::close(ends[0]);
    ::close(ends[1]);
    errno = 0;
    LONGS_EQUAL(-1, ::rmdir("/no/such/directory"));
    LONGS_EQUAL(ENOENT, errno);
    LONGS_EQUAL(-1, ::syscall(5000L));
    LONGS_EQUAL(ENOSYS, errno);
}

TEST(Mocks, OtherThreadsReachTheSystem) {
    mock_calls({"getppid"});
    pid_t theirs = 0;
    std::thread([&theirs] { theirs = ::getppid(); }).join();
    unmock_calls();
    LONGS_EQUAL(::getppid(), theirs);
}

TEST(Mocks, AProcessThatIsMadeRunsOnItsOwn) {
    const pid_t child = ::vfork();
    if (child == 0) {
        ::_exit(3);
    }
    int status = 0;
    LONGS_EQUAL(child, ::waitpid(child, &status, 0));
    LONGS_EQUAL(3, WEXITSTATUS(status));
}

// --- What must fail ----------------------------------------------------------------------------------

namespace {
/// What a test with this body reports. It runs as a test of its own, inside this one.
struct Trial : WithMockedCalls {
    static inline std::function<void()> body;
    void testBody() override { body(); }
};
void fails_with(const char* message, std::function<void()> body) {
    // A test that fails ends by a jump, over the destructors of CppUMock's own texts.
    IGNORE_ALL_LEAKS_IN_TEST();
#ifdef __SANITIZE_ADDRESS__
    const __lsan::ScopedDisabler not_ours;
#endif
    Trial::body = std::move(body);
    TestTestingFixture fixture;
    fixture.setTestFunction([] {
        Trial trial;
        trial.testBody();
        trial.teardown();
    });
    fixture.runAllTests();
    unmock_calls();
    mock().clear();
    LONGS_EQUAL(1, fixture.getFailureCount());
    STRCMP_CONTAINS(message, fixture.getOutput().asCharString());
}
}  // namespace

TEST(Mocks, ACallThatIsNotExpectedFailsTheTest) {
    fails_with("Unexpected call to function: close", [] {
        mock_calls({"close"});
        ::close(3);
    });
}
TEST(Mocks, SoDoesAWrongValue) {
    fails_with("Unexpected parameter value to parameter \"fd\" to function \"close\"", [] {
        mock_calls({"close"});
        mock().expectOneCall("close").withParameter("fd", 3);
        ::close(4);
    });
}
TEST(Mocks, SoDoesACallThatNeverComes) {
    fails_with("Expected call WAS NOT fulfilled", [] {
        mock_calls({"fsync"});
        mock().expectOneCall("fsync").withParameter("fd", 3);
    });
}
TEST(Mocks, SoDoesANameThatIsNoCall) {
    fails_with("there is no system call opne to mock", [] { mock_calls({"opne"}); });
}
TEST(Mocks, SoDoesAnArgumentThatIsNotInTheList) {
    fails_with("argv", [] {
        mock_calls({"execve"});
        const std::array<const char*, 3> wanted{"ls", "-l", nullptr};
        mock()
            .expectOneCall("execve")
            .withParameter("path", "/bin/ls")
            .withParameterOfType("char *const []", "argv", wanted.data())
            .ignoreOtherParameters();
        char name[] = "ls", other[] = "-a";
        std::array<char*, 3> given{name, other, nullptr};
        ::execve("/bin/ls", given.data(), nullptr);
    });
}

// --- What does not return -------------------------------------------------------------------------------

namespace {
bool came_back = false;
/// Whether a test that ends with this call passes, and does not go on behind it.
void ends_there(const char* name, int status, void (*call)()) {
    static std::string called;
    static int expected_status;
    static void (*action)();
    called = name;
    expected_status = status;
    action = call;
    came_back = false;
    TestTestingFixture fixture;
    fixture.setTestFunction([] {
        mock_calls({called});
        mock()
            .expectOneCall(called.c_str())
            .withParameter(called == "exit" ? "error_code" : "status", expected_status);
        action();
        came_back = true;
    });
    fixture.runAllTests();
    LONGS_EQUAL(0, fixture.getFailureCount());
    CHECK_FALSE(came_back);
    mock().checkExpectations();
}
}  // namespace

TEST(Mocks, AProgramsEndIsTheEndOfTheTest) {
    ends_there("_exit", 3, [] { ::_exit(3); });
    ends_there("exit_group", 4, [] { ::syscall(SYS_exit_group, 4); });
    ends_there("exit", 5, [] { ::syscall(SYS_exit, 5); });
}
