// SPDX-License-Identifier: Apache-2.0
// Made by tools/make_syscall_mocks.py from mocks/syscalls.def. Change those, not this.
/** @file functions_test.cpp @brief Every library function once, with every parameter expected. */
#include "every_call.hpp"

TEST_GROUP_BASE(EveryFunction, WithMockedCalls) {};

TEST(EveryFunction, accept) {
    mock_calls({"accept"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    Sample addrlen{12};
    mock().expectOneCall("accept")
        .withParameter("sockfd", expected(sockfd))
        .withOutputParameterReturning("addr", addr.after(), Sample::size)
        .withParameter("addrlen", addrlen.before(), sizeof(std::remove_pointer_t<socklen_t *>))
        .withOutputParameterReturning("addrlen", addrlen.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::accept(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("accept").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::accept(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, accept4) {
    mock_calls({"accept4"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    Sample addrlen{12};
    const auto flags = number<int>(13);
    mock().expectOneCall("accept4")
        .withParameter("sockfd", expected(sockfd))
        .withOutputParameterReturning("addr", addr.after(), Sample::size)
        .withParameter("addrlen", addrlen.before(), sizeof(std::remove_pointer_t<socklen_t *>))
        .withOutputParameterReturning("addrlen", addrlen.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::accept4(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>(), flags));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("accept4").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::accept4(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, access) {
    mock_calls({"access"});
    const char* const path = "the path";
    const auto mode = number<int>(11);
    mock().expectOneCall("access")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::access(path, mode));
    mock().expectOneCall("access").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::access(path, mode));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, acct) {
    mock_calls({"acct"});
    const char* const path = "the path";
    mock().expectOneCall("acct")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::acct(path));
    mock().expectOneCall("acct").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::acct(path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, adjtimex) {
    mock_calls({"adjtimex"});
    Sample buf{10};
    mock().expectOneCall("adjtimex")
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct timex *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::adjtimex(buf.as<struct timex *>()));
    buf.check_written();
    mock().expectOneCall("adjtimex").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::adjtimex(buf.as<struct timex *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, alarm) {
    mock_calls({"alarm"});
    const auto seconds = number<unsigned int>(10);
    mock().expectOneCall("alarm")
        .withParameter("seconds", expected(seconds))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::alarm(seconds));
}

TEST(EveryFunction, bind) {
    mock_calls({"bind"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    const auto addrlen = number<socklen_t>(2);
    mock().expectOneCall("bind")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("addr", addr.before(), addrlen)
        .withParameter("addrlen", expected(addrlen))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::bind(sockfd, addr.as<const struct sockaddr *>(), addrlen));
    mock().expectOneCall("bind").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::bind(sockfd, addr.as<const struct sockaddr *>(), addrlen));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, brk) {
    mock_calls({"brk"});
    Sample addr{10};
    mock().expectOneCall("brk")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::brk(addr.as<void *>()));
    mock().expectOneCall("brk").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::brk(addr.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, chdir) {
    mock_calls({"chdir"});
    const char* const path = "the path";
    mock().expectOneCall("chdir")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::chdir(path));
    mock().expectOneCall("chdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::chdir(path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, chmod) {
    mock_calls({"chmod"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("chmod")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::chmod(path, mode));
    mock().expectOneCall("chmod").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::chmod(path, mode));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, chown) {
    mock_calls({"chown"});
    const char* const path = "the path";
    const auto owner = number<uid_t>(11);
    const auto group = number<gid_t>(12);
    mock().expectOneCall("chown")
        .withParameter("path", path)
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::chown(path, owner, group));
    mock().expectOneCall("chown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::chown(path, owner, group));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, chroot) {
    mock_calls({"chroot"});
    const char* const path = "the path";
    mock().expectOneCall("chroot")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::chroot(path));
    mock().expectOneCall("chroot").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::chroot(path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, clock_adjtime) {
    mock_calls({"clock_adjtime"});
    const auto clk_id = number<clockid_t>(10);
    Sample buf{11};
    mock().expectOneCall("clock_adjtime")
        .withParameter("clk_id", expected(clk_id))
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct timex *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::clock_adjtime(clk_id, buf.as<struct timex *>()));
    buf.check_written();
    mock().expectOneCall("clock_adjtime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::clock_adjtime(clk_id, buf.as<struct timex *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, clock_getres) {
    mock_calls({"clock_getres"});
    const auto clockid = number<clockid_t>(10);
    Sample res{11};
    mock().expectOneCall("clock_getres")
        .withParameter("clockid", expected(clockid))
        .withOutputParameterReturning("res", res.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::clock_getres(clockid, res.as<struct timespec *>()));
    res.check_written();
    mock().expectOneCall("clock_getres").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::clock_getres(clockid, res.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, clock_gettime) {
    mock_calls({"clock_gettime"});
    const auto clockid = number<clockid_t>(10);
    Sample tp{11};
    mock().expectOneCall("clock_gettime")
        .withParameter("clockid", expected(clockid))
        .withOutputParameterReturning("tp", tp.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::clock_gettime(clockid, tp.as<struct timespec *>()));
    tp.check_written();
    mock().expectOneCall("clock_gettime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::clock_gettime(clockid, tp.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, clock_nanosleep) {
    mock_calls({"clock_nanosleep"});
    const auto clockid = number<clockid_t>(10);
    const auto flags = number<int>(11);
    Sample t{12};
    Sample remain{13};
    mock().expectOneCall("clock_nanosleep")
        .withParameter("clockid", expected(clockid))
        .withParameter("flags", expected(flags))
        .withParameter("t", t.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withOutputParameterReturning("remain", remain.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::clock_nanosleep(clockid, flags, t.as<const struct timespec *>(), remain.as<struct timespec *>()));
    remain.check_written();
    mock().expectOneCall("clock_nanosleep").ignoreOtherParameters().andReturnValue(-EPERM);
    LONGS_EQUAL(EPERM, ::clock_nanosleep(clockid, flags, t.as<const struct timespec *>(), remain.as<struct timespec *>()));
}

TEST(EveryFunction, clock_settime) {
    mock_calls({"clock_settime"});
    const auto clockid = number<clockid_t>(10);
    Sample tp{11};
    mock().expectOneCall("clock_settime")
        .withParameter("clockid", expected(clockid))
        .withParameter("tp", tp.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::clock_settime(clockid, tp.as<const struct timespec *>()));
    mock().expectOneCall("clock_settime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::clock_settime(clockid, tp.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, close) {
    mock_calls({"close"});
    const auto fd = number<int>(10);
    mock().expectOneCall("close")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::close(fd));
    mock().expectOneCall("close").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::close(fd));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 34)
TEST(EveryFunction, close_range) {
    mock_calls({"close_range"});
    const auto first = number<unsigned int>(10);
    const auto last = number<unsigned int>(11);
    const auto flags = number<int>(12);
    mock().expectOneCall("close_range")
        .withParameter("first", expected(first))
        .withParameter("last", expected(last))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::close_range(first, last, flags));
    mock().expectOneCall("close_range").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::close_range(first, last, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, connect) {
    mock_calls({"connect"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    const auto addrlen = number<socklen_t>(2);
    mock().expectOneCall("connect")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("addr", addr.before(), addrlen)
        .withParameter("addrlen", expected(addrlen))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::connect(sockfd, addr.as<const struct sockaddr *>(), addrlen));
    mock().expectOneCall("connect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::connect(sockfd, addr.as<const struct sockaddr *>(), addrlen));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, copy_file_range) {
    mock_calls({"copy_file_range"});
    const auto fd_in = number<int>(10);
    Sample off_in{11};
    const auto fd_out = number<int>(12);
    Sample off_out{13};
    const auto size = number<size_t>(14);
    const auto flags = number<unsigned int>(15);
    mock().expectOneCall("copy_file_range")
        .withParameter("fd_in", expected(fd_in))
        .withParameter("off_in", off_in.before(), sizeof(std::remove_pointer_t<off_t *>))
        .withOutputParameterReturning("off_in", off_in.after(), Sample::size)
        .withParameter("fd_out", expected(fd_out))
        .withParameter("off_out", off_out.before(), sizeof(std::remove_pointer_t<off_t *>))
        .withOutputParameterReturning("off_out", off_out.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::copy_file_range(fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    off_in.check_written();
    off_out.check_written();
    mock().expectOneCall("copy_file_range").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::copy_file_range(fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, creat) {
    mock_calls({"creat"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("creat")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::creat(path, mode));
    mock().expectOneCall("creat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::creat(path, mode));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, dup) {
    mock_calls({"dup"});
    const auto oldfd = number<int>(10);
    mock().expectOneCall("dup")
        .withParameter("oldfd", expected(oldfd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::dup(oldfd));
    mock().expectOneCall("dup").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::dup(oldfd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, dup2) {
    mock_calls({"dup2"});
    const auto oldfd = number<int>(10);
    const auto newfd = number<int>(11);
    mock().expectOneCall("dup2")
        .withParameter("oldfd", expected(oldfd))
        .withParameter("newfd", expected(newfd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::dup2(oldfd, newfd));
    mock().expectOneCall("dup2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::dup2(oldfd, newfd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, dup3) {
    mock_calls({"dup3"});
    const auto oldfd = number<int>(10);
    const auto newfd = number<int>(11);
    const auto flags = number<int>(12);
    mock().expectOneCall("dup3")
        .withParameter("oldfd", expected(oldfd))
        .withParameter("newfd", expected(newfd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::dup3(oldfd, newfd, flags));
    mock().expectOneCall("dup3").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::dup3(oldfd, newfd, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, epoll_create) {
    mock_calls({"epoll_create"});
    const auto size = number<int>(10);
    mock().expectOneCall("epoll_create")
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::epoll_create(size));
    mock().expectOneCall("epoll_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::epoll_create(size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, epoll_create1) {
    mock_calls({"epoll_create1"});
    const auto flags = number<int>(10);
    mock().expectOneCall("epoll_create1")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::epoll_create1(flags));
    mock().expectOneCall("epoll_create1").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::epoll_create1(flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, epoll_ctl) {
    mock_calls({"epoll_ctl"});
    const auto epfd = number<int>(10);
    const auto op = number<int>(11);
    const auto fd = number<int>(12);
    Sample event{13};
    mock().expectOneCall("epoll_ctl")
        .withParameter("epfd", expected(epfd))
        .withParameter("op", expected(op))
        .withParameter("fd", expected(fd))
        .withParameter("event", event.before(), sizeof(std::remove_pointer_t<struct epoll_event *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::epoll_ctl(epfd, op, fd, event.as<struct epoll_event *>()));
    mock().expectOneCall("epoll_ctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::epoll_ctl(epfd, op, fd, event.as<struct epoll_event *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, epoll_pwait) {
    mock_calls({"epoll_pwait"});
    const auto epfd = number<int>(10);
    Sample events{11};
    const auto n = number<int>(2);
    const auto timeout = number<int>(13);
    Sample sigmask{14};
    mock().expectOneCall("epoll_pwait")
        .withParameter("epfd", expected(epfd))
        .withOutputParameterReturning("events", events.after(), Sample::size)
        .withParameter("n", expected(n))
        .withParameter("timeout", expected(timeout))
        .withParameter("sigmask", sigmask.before(), _NSIG / 8)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::epoll_pwait(epfd, events.as<struct epoll_event *>(), n, timeout, sigmask.as<const sigset_t *>()));
    events.check_written();
    mock().expectOneCall("epoll_pwait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::epoll_pwait(epfd, events.as<struct epoll_event *>(), n, timeout, sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 35)
TEST(EveryFunction, epoll_pwait2) {
    mock_calls({"epoll_pwait2"});
    const auto epfd = number<int>(10);
    Sample events{11};
    const auto n = number<int>(2);
    Sample timeout{13};
    Sample sigmask{14};
    mock().expectOneCall("epoll_pwait2")
        .withParameter("epfd", expected(epfd))
        .withOutputParameterReturning("events", events.after(), Sample::size)
        .withParameter("n", expected(n))
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withParameter("sigmask", sigmask.before(), _NSIG / 8)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::epoll_pwait2(epfd, events.as<struct epoll_event *>(), n, timeout.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    events.check_written();
    mock().expectOneCall("epoll_pwait2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::epoll_pwait2(epfd, events.as<struct epoll_event *>(), n, timeout.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, epoll_wait) {
    mock_calls({"epoll_wait"});
    const auto epfd = number<int>(10);
    Sample events{11};
    const auto n = number<int>(2);
    const auto timeout = number<int>(13);
    mock().expectOneCall("epoll_wait")
        .withParameter("epfd", expected(epfd))
        .withOutputParameterReturning("events", events.after(), Sample::size)
        .withParameter("n", expected(n))
        .withParameter("timeout", expected(timeout))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::epoll_wait(epfd, events.as<struct epoll_event *>(), n, timeout));
    events.check_written();
    mock().expectOneCall("epoll_wait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::epoll_wait(epfd, events.as<struct epoll_event *>(), n, timeout));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, eventfd) {
    mock_calls({"eventfd"});
    const auto initval = number<unsigned int>(10);
    const auto flags = number<int>(11);
    mock().expectOneCall("eventfd")
        .withParameter("initval", expected(initval))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::eventfd(initval, flags));
    mock().expectOneCall("eventfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::eventfd(initval, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, execve) {
    mock_calls({"execve"});
    const char* const path = "the path";
    const List argv{"one", "two"};
    const List envp{"one", "two"};
    mock().expectOneCall("execve")
        .withParameter("path", path)
        .withParameterOfType("char *const []", "argv", argv.same())
        .withParameterOfType("char *const []", "envp", envp.same())
        .andReturnValue(7);
    LONGS_EQUAL(7, ::execve(path, argv.as<char *const *>(), envp.as<char *const *>()));
    mock().expectOneCall("execve").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::execve(path, argv.as<char *const *>(), envp.as<char *const *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 34)
TEST(EveryFunction, execveat) {
    mock_calls({"execveat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const List argv{"one", "two"};
    const List envp{"one", "two"};
    const auto flags = number<int>(14);
    mock().expectOneCall("execveat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameterOfType("char *const []", "argv", argv.same())
        .withParameterOfType("char *const []", "envp", envp.same())
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::execveat(dirfd, path, argv.as<char *const *>(), envp.as<char *const *>(), flags));
    mock().expectOneCall("execveat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::execveat(dirfd, path, argv.as<char *const *>(), envp.as<char *const *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, faccessat) {
    mock_calls({"faccessat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto mode = number<int>(12);
    const auto flags = number<int>(13);
    mock().expectOneCall("faccessat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::faccessat(dirfd, path, mode, flags));
    mock().expectOneCall("faccessat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::faccessat(dirfd, path, mode, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fallocate) {
    mock_calls({"fallocate"});
    const auto fd = number<int>(10);
    const auto mode = number<int>(11);
    const auto offset = number<off_t>(12);
    const auto size = number<off_t>(13);
    mock().expectOneCall("fallocate")
        .withParameter("fd", expected(fd))
        .withParameter("mode", expected(mode))
        .withParameter("offset", expected(offset))
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fallocate(fd, mode, offset, size));
    mock().expectOneCall("fallocate").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fallocate(fd, mode, offset, size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fanotify_init) {
    mock_calls({"fanotify_init"});
    const auto flags = number<unsigned int>(10);
    const auto event_f_flags = number<unsigned int>(11);
    mock().expectOneCall("fanotify_init")
        .withParameter("flags", expected(flags))
        .withParameter("event_f_flags", expected(event_f_flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fanotify_init(flags, event_f_flags));
    mock().expectOneCall("fanotify_init").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fanotify_init(flags, event_f_flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fanotify_mark) {
    mock_calls({"fanotify_mark"});
    const auto fanotify_fd = number<int>(10);
    const auto flags = number<unsigned int>(11);
    const auto mask = number<uint64_t>(12);
    const auto dirfd = number<int>(13);
    const char* const path = "the path";
    mock().expectOneCall("fanotify_mark")
        .withParameter("fanotify_fd", expected(fanotify_fd))
        .withParameter("flags", expected(flags))
        .withParameter("mask", expected(mask))
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fanotify_mark(fanotify_fd, flags, mask, dirfd, path));
    mock().expectOneCall("fanotify_mark").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fanotify_mark(fanotify_fd, flags, mask, dirfd, path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fchdir) {
    mock_calls({"fchdir"});
    const auto fd = number<int>(10);
    mock().expectOneCall("fchdir")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fchdir(fd));
    mock().expectOneCall("fchdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fchdir(fd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fchmod) {
    mock_calls({"fchmod"});
    const auto fd = number<int>(10);
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("fchmod")
        .withParameter("fd", expected(fd))
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fchmod(fd, mode));
    mock().expectOneCall("fchmod").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fchmod(fd, mode));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fchmodat) {
    mock_calls({"fchmodat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto mode = number<mode_t>(12);
    const auto flags = number<int>(13);
    mock().expectOneCall("fchmodat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fchmodat(dirfd, path, mode, flags));
    mock().expectOneCall("fchmodat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fchmodat(dirfd, path, mode, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fchown) {
    mock_calls({"fchown"});
    const auto fd = number<int>(10);
    const auto owner = number<uid_t>(11);
    const auto group = number<gid_t>(12);
    mock().expectOneCall("fchown")
        .withParameter("fd", expected(fd))
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fchown(fd, owner, group));
    mock().expectOneCall("fchown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fchown(fd, owner, group));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fchownat) {
    mock_calls({"fchownat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto owner = number<uid_t>(12);
    const auto group = number<gid_t>(13);
    const auto flags = number<int>(14);
    mock().expectOneCall("fchownat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fchownat(dirfd, path, owner, group, flags));
    mock().expectOneCall("fchownat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fchownat(dirfd, path, owner, group, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fdatasync) {
    mock_calls({"fdatasync"});
    const auto fd = number<int>(10);
    mock().expectOneCall("fdatasync")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fdatasync(fd));
    mock().expectOneCall("fdatasync").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fdatasync(fd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fexecve) {
    mock_calls({"fexecve"});
    const auto fd = number<int>(10);
    const List argv{"one", "two"};
    const List envp{"one", "two"};
    mock().expectOneCall("fexecve")
        .withParameter("fd", expected(fd))
        .withParameterOfType("char *const []", "argv", argv.same())
        .withParameterOfType("char *const []", "envp", envp.same())
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fexecve(fd, argv.as<char *const *>(), envp.as<char *const *>()));
    mock().expectOneCall("fexecve").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fexecve(fd, argv.as<char *const *>(), envp.as<char *const *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fgetxattr) {
    mock_calls({"fgetxattr"});
    const auto fd = number<int>(10);
    const char* const name = "the name";
    Sample value{12};
    const auto size = number<size_t>(2);
    mock().expectOneCall("fgetxattr")
        .withParameter("fd", expected(fd))
        .withParameter("name", name)
        .withOutputParameterReturning("value", value.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fgetxattr(fd, name, value.as<void *>(), size));
    value.check_written();
    mock().expectOneCall("fgetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fgetxattr(fd, name, value.as<void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, flistxattr) {
    mock_calls({"flistxattr"});
    const auto fd = number<int>(10);
    Sample list{11};
    const auto size = number<size_t>(12);
    mock().expectOneCall("flistxattr")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::flistxattr(fd, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("flistxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::flistxattr(fd, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, flock) {
    mock_calls({"flock"});
    const auto fd = number<int>(10);
    const auto op = number<int>(11);
    mock().expectOneCall("flock")
        .withParameter("fd", expected(fd))
        .withParameter("op", expected(op))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::flock(fd, op));
    mock().expectOneCall("flock").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::flock(fd, op));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fork) {
    mock_calls({"fork"});
    mock().expectOneCall("fork")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fork());
    mock().expectOneCall("fork").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fork());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fremovexattr) {
    mock_calls({"fremovexattr"});
    const auto fd = number<int>(10);
    const char* const name = "the name";
    mock().expectOneCall("fremovexattr")
        .withParameter("fd", expected(fd))
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fremovexattr(fd, name));
    mock().expectOneCall("fremovexattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fremovexattr(fd, name));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, fsconfig) {
    mock_calls({"fsconfig"});
    const auto fd = number<int>(10);
    const auto cmd = number<unsigned int>(11);
    const char* const key = "the key";
    Sample value{13};
    const auto aux = number<int>(14);
    mock().expectOneCall("fsconfig")
        .withParameter("fd", expected(fd))
        .withParameter("cmd", expected(cmd))
        .withParameter("key", key)
        .withParameter("value", static_cast<const void*>(value.place()))
        .withParameter("aux", expected(aux))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fsconfig(fd, cmd, key, value.as<const void *>(), aux));
    mock().expectOneCall("fsconfig").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fsconfig(fd, cmd, key, value.as<const void *>(), aux));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, fsetxattr) {
    mock_calls({"fsetxattr"});
    const auto fd = number<int>(10);
    const char* const name = "the name";
    Sample value{12};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(14);
    mock().expectOneCall("fsetxattr")
        .withParameter("fd", expected(fd))
        .withParameter("name", name)
        .withParameter("value", value.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fsetxattr(fd, name, value.as<const void *>(), size, flags));
    mock().expectOneCall("fsetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fsetxattr(fd, name, value.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, fsmount) {
    mock_calls({"fsmount"});
    const auto fsfd = number<int>(10);
    const auto flags = number<unsigned int>(11);
    const auto attr_flags = number<unsigned int>(12);
    mock().expectOneCall("fsmount")
        .withParameter("fsfd", expected(fsfd))
        .withParameter("flags", expected(flags))
        .withParameter("attr_flags", expected(attr_flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fsmount(fsfd, flags, attr_flags));
    mock().expectOneCall("fsmount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fsmount(fsfd, flags, attr_flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, fsopen) {
    mock_calls({"fsopen"});
    const char* const fsname = "the fsname";
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("fsopen")
        .withParameter("fsname", fsname)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fsopen(fsname, flags));
    mock().expectOneCall("fsopen").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fsopen(fsname, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, fspick) {
    mock_calls({"fspick"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("fspick")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fspick(dirfd, path, flags));
    mock().expectOneCall("fspick").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fspick(dirfd, path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 33)
TEST(EveryFunction, fstat) {
    mock_calls({"fstat"});
    const auto fd = number<int>(10);
    Sample statbuf{11};
    mock().expectOneCall("fstat")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fstat(fd, statbuf.as<struct stat *>()));
    statbuf.check_written();
    mock().expectOneCall("fstat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fstat(fd, statbuf.as<struct stat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 33)
TEST(EveryFunction, fstatat) {
    mock_calls({"fstatat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample statbuf{12};
    const auto flags = number<int>(13);
    mock().expectOneCall("fstatat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fstatat(dirfd, path, statbuf.as<struct stat *>(), flags));
    statbuf.check_written();
    mock().expectOneCall("fstatat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fstatat(dirfd, path, statbuf.as<struct stat *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, fstatfs) {
    mock_calls({"fstatfs"});
    const auto fd = number<int>(10);
    Sample buf{11};
    mock().expectOneCall("fstatfs")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fstatfs(fd, buf.as<struct statfs *>()));
    buf.check_written();
    mock().expectOneCall("fstatfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fstatfs(fd, buf.as<struct statfs *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, fsync) {
    mock_calls({"fsync"});
    const auto fd = number<int>(10);
    mock().expectOneCall("fsync")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::fsync(fd));
    mock().expectOneCall("fsync").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::fsync(fd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, ftruncate) {
    mock_calls({"ftruncate"});
    const auto fd = number<int>(10);
    const auto length = number<off_t>(11);
    mock().expectOneCall("ftruncate")
        .withParameter("fd", expected(fd))
        .withParameter("length", expected(length))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::ftruncate(fd, length));
    mock().expectOneCall("ftruncate").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::ftruncate(fd, length));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, futimens) {
    mock_calls({"futimens"});
    const auto fd = number<int>(10);
    Sample times{11};
    mock().expectOneCall("futimens")
        .withParameter("fd", expected(fd))
        .withParameter("times", times.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::futimens(fd, times.as<const struct timespec *>()));
    mock().expectOneCall("futimens").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::futimens(fd, times.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, futimesat) {
    mock_calls({"futimesat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample times{12};
    mock().expectOneCall("futimesat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("times", times.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct timeval *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::futimesat(dirfd, path, times.as<const struct timeval *>()));
    mock().expectOneCall("futimesat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::futimesat(dirfd, path, times.as<const struct timeval *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getcpu) {
    mock_calls({"getcpu"});
    Sample cpu{10};
    Sample node{11};
    mock().expectOneCall("getcpu")
        .withOutputParameterReturning("cpu", cpu.after(), Sample::size)
        .withOutputParameterReturning("node", node.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getcpu(cpu.as<unsigned int *>(), node.as<unsigned int *>()));
    cpu.check_written();
    node.check_written();
    mock().expectOneCall("getcpu").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getcpu(cpu.as<unsigned int *>(), node.as<unsigned int *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getcwd) {
    mock_calls({"getcwd"});
    Sample buf{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("getcwd")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(somewhere());
    POINTERS_EQUAL(somewhere(), reinterpret_cast<void*>(::getcwd(buf.as<char *>(), size)));
    buf.check_written();
    mock().expectOneCall("getcwd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    POINTERS_EQUAL(nullptr, reinterpret_cast<void*>(::getcwd(buf.as<char *>(), size)));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 30)
TEST(EveryFunction, getdents64) {
    mock_calls({"getdents64"});
    const auto fd = number<int>(10);
    Sample dirp{11};
    const auto count = number<size_t>(2);
    mock().expectOneCall("getdents64")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("dirp", dirp.after(), Sample::size)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getdents64(fd, dirp.as<void *>(), count));
    dirp.check_written();
    mock().expectOneCall("getdents64").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getdents64(fd, dirp.as<void *>(), count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, getdomainname) {
    mock_calls({"getdomainname"});
    Sample name{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("getdomainname")
        .withOutputParameterReturning("name", name.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getdomainname(name.as<char *>(), size));
    name.check_written();
    mock().expectOneCall("getdomainname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getdomainname(name.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getegid) {
    mock_calls({"getegid"});
    mock().expectOneCall("getegid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getegid());
}

TEST(EveryFunction, geteuid) {
    mock_calls({"geteuid"});
    mock().expectOneCall("geteuid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::geteuid());
}

TEST(EveryFunction, getgid) {
    mock_calls({"getgid"});
    mock().expectOneCall("getgid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getgid());
}

TEST(EveryFunction, getgroups) {
    mock_calls({"getgroups"});
    const auto size = number<int>(2);
    Sample list{11};
    mock().expectOneCall("getgroups")
        .withParameter("size", expected(size))
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getgroups(size, list.as<gid_t *>()));
    list.check_written();
    mock().expectOneCall("getgroups").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getgroups(size, list.as<gid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, gethostname) {
    mock_calls({"gethostname"});
    Sample name{10};
    const auto size = number<size_t>(11);
    mock().expectOneCall("gethostname")
        .withOutputParameterReturning("name", name.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::gethostname(name.as<char *>(), size));
    name.check_written();
    mock().expectOneCall("gethostname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::gethostname(name.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getitimer) {
    mock_calls({"getitimer"});
    const auto which = number<__itimer_which_t>(10);
    Sample curr_value{11};
    mock().expectOneCall("getitimer")
        .withParameter("which", expected(which))
        .withOutputParameterReturning("curr_value", curr_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getitimer(which, curr_value.as<struct itimerval *>()));
    curr_value.check_written();
    mock().expectOneCall("getitimer").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getitimer(which, curr_value.as<struct itimerval *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getpagesize) {
    mock_calls({"getpagesize"});
    mock().expectOneCall("getpagesize")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getpagesize());
}

TEST(EveryFunction, getpeername) {
    mock_calls({"getpeername"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    Sample addrlen{12};
    mock().expectOneCall("getpeername")
        .withParameter("sockfd", expected(sockfd))
        .withOutputParameterReturning("addr", addr.after(), Sample::size)
        .withParameter("addrlen", addrlen.before(), sizeof(std::remove_pointer_t<socklen_t *>))
        .withOutputParameterReturning("addrlen", addrlen.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getpeername(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("getpeername").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getpeername(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getpgid) {
    mock_calls({"getpgid"});
    const auto pid = number<pid_t>(10);
    mock().expectOneCall("getpgid")
        .withParameter("pid", expected(pid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getpgid(pid));
    mock().expectOneCall("getpgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getpgid(pid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getpgrp) {
    mock_calls({"getpgrp"});
    mock().expectOneCall("getpgrp")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getpgrp());
    mock().expectOneCall("getpgrp").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getpgrp());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getpid) {
    mock_calls({"getpid"});
    mock().expectOneCall("getpid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getpid());
    mock().expectOneCall("getpid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getpid());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getppid) {
    mock_calls({"getppid"});
    mock().expectOneCall("getppid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getppid());
    mock().expectOneCall("getppid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getppid());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getpriority) {
    mock_calls({"getpriority"});
    const auto which = number<__priority_which_t>(10);
    const auto who = number<id_t>(11);
    mock().expectOneCall("getpriority")
        .withParameter("which", expected(which))
        .withParameter("who", expected(who))
        .andReturnValue(7);
    LONGS_EQUAL(13, ::getpriority(which, who));
    mock().expectOneCall("getpriority").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getpriority(which, who));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getrandom) {
    mock_calls({"getrandom"});
    Sample buf{10};
    const auto size = number<size_t>(2);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("getrandom")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getrandom(buf.as<void *>(), size, flags));
    buf.check_written();
    mock().expectOneCall("getrandom").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getrandom(buf.as<void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getresgid) {
    mock_calls({"getresgid"});
    Sample rgid{10};
    Sample egid{11};
    Sample sgid{12};
    mock().expectOneCall("getresgid")
        .withOutputParameterReturning("rgid", rgid.after(), Sample::size)
        .withOutputParameterReturning("egid", egid.after(), Sample::size)
        .withOutputParameterReturning("sgid", sgid.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getresgid(rgid.as<gid_t *>(), egid.as<gid_t *>(), sgid.as<gid_t *>()));
    rgid.check_written();
    egid.check_written();
    sgid.check_written();
    mock().expectOneCall("getresgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getresgid(rgid.as<gid_t *>(), egid.as<gid_t *>(), sgid.as<gid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getresuid) {
    mock_calls({"getresuid"});
    Sample ruid{10};
    Sample euid{11};
    Sample suid{12};
    mock().expectOneCall("getresuid")
        .withOutputParameterReturning("ruid", ruid.after(), Sample::size)
        .withOutputParameterReturning("euid", euid.after(), Sample::size)
        .withOutputParameterReturning("suid", suid.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getresuid(ruid.as<uid_t *>(), euid.as<uid_t *>(), suid.as<uid_t *>()));
    ruid.check_written();
    euid.check_written();
    suid.check_written();
    mock().expectOneCall("getresuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getresuid(ruid.as<uid_t *>(), euid.as<uid_t *>(), suid.as<uid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getrlimit) {
    mock_calls({"getrlimit"});
    const auto resource = number<__rlimit_resource_t>(10);
    Sample rlim{11};
    mock().expectOneCall("getrlimit")
        .withParameter("resource", expected(resource))
        .withOutputParameterReturning("rlim", rlim.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getrlimit(resource, rlim.as<struct rlimit *>()));
    rlim.check_written();
    mock().expectOneCall("getrlimit").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getrlimit(resource, rlim.as<struct rlimit *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getrusage) {
    mock_calls({"getrusage"});
    const auto who = number<__rusage_who_t>(10);
    Sample usage{11};
    mock().expectOneCall("getrusage")
        .withParameter("who", expected(who))
        .withOutputParameterReturning("usage", usage.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getrusage(who, usage.as<struct rusage *>()));
    usage.check_written();
    mock().expectOneCall("getrusage").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getrusage(who, usage.as<struct rusage *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getsid) {
    mock_calls({"getsid"});
    const auto pid = number<pid_t>(10);
    mock().expectOneCall("getsid")
        .withParameter("pid", expected(pid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getsid(pid));
    mock().expectOneCall("getsid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getsid(pid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getsockname) {
    mock_calls({"getsockname"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    Sample addrlen{12};
    mock().expectOneCall("getsockname")
        .withParameter("sockfd", expected(sockfd))
        .withOutputParameterReturning("addr", addr.after(), Sample::size)
        .withParameter("addrlen", addrlen.before(), sizeof(std::remove_pointer_t<socklen_t *>))
        .withOutputParameterReturning("addrlen", addrlen.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getsockname(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("getsockname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getsockname(sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getsockopt) {
    mock_calls({"getsockopt"});
    const auto sockfd = number<int>(10);
    const auto level = number<int>(11);
    const auto optname = number<int>(12);
    Sample optval{13};
    Sample optlen{14};
    mock().expectOneCall("getsockopt")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("level", expected(level))
        .withParameter("optname", expected(optname))
        .withOutputParameterReturning("optval", optval.after(), Sample::size)
        .withParameter("optlen", optlen.before(), sizeof(std::remove_pointer_t<socklen_t *>))
        .withOutputParameterReturning("optlen", optlen.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getsockopt(sockfd, level, optname, optval.as<void *>(), optlen.as<socklen_t *>()));
    optval.check_written();
    optlen.check_written();
    mock().expectOneCall("getsockopt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getsockopt(sockfd, level, optname, optval.as<void *>(), optlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 30)
TEST(EveryFunction, gettid) {
    mock_calls({"gettid"});
    mock().expectOneCall("gettid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::gettid());
    mock().expectOneCall("gettid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::gettid());
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, gettimeofday) {
    mock_calls({"gettimeofday"});
    Sample tv{10};
    Sample tz{11};
    mock().expectOneCall("gettimeofday")
        .withOutputParameterReturning("tv", tv.after(), Sample::size)
        .withParameter("tz", static_cast<void*>(tz.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::gettimeofday(tv.as<struct timeval *>(), tz.as<void *>()));
    tv.check_written();
    mock().expectOneCall("gettimeofday").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::gettimeofday(tv.as<struct timeval *>(), tz.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, getuid) {
    mock_calls({"getuid"});
    mock().expectOneCall("getuid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getuid());
}

TEST(EveryFunction, getxattr) {
    mock_calls({"getxattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    Sample value{12};
    const auto size = number<size_t>(2);
    mock().expectOneCall("getxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withOutputParameterReturning("value", value.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::getxattr(path, name, value.as<void *>(), size));
    value.check_written();
    mock().expectOneCall("getxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::getxattr(path, name, value.as<void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, inotify_add_watch) {
    mock_calls({"inotify_add_watch"});
    const auto fd = number<int>(10);
    const char* const path = "the path";
    const auto mask = number<uint32_t>(12);
    mock().expectOneCall("inotify_add_watch")
        .withParameter("fd", expected(fd))
        .withParameter("path", path)
        .withParameter("mask", expected(mask))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::inotify_add_watch(fd, path, mask));
    mock().expectOneCall("inotify_add_watch").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::inotify_add_watch(fd, path, mask));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, inotify_init) {
    mock_calls({"inotify_init"});
    mock().expectOneCall("inotify_init")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::inotify_init());
    mock().expectOneCall("inotify_init").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::inotify_init());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, inotify_init1) {
    mock_calls({"inotify_init1"});
    const auto flags = number<int>(10);
    mock().expectOneCall("inotify_init1")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::inotify_init1(flags));
    mock().expectOneCall("inotify_init1").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::inotify_init1(flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, inotify_rm_watch) {
    mock_calls({"inotify_rm_watch"});
    const auto fd = number<int>(10);
    const auto wd = number<int>(11);
    mock().expectOneCall("inotify_rm_watch")
        .withParameter("fd", expected(fd))
        .withParameter("wd", expected(wd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::inotify_rm_watch(fd, wd));
    mock().expectOneCall("inotify_rm_watch").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::inotify_rm_watch(fd, wd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, ioperm) {
    mock_calls({"ioperm"});
    const auto from = number<unsigned long>(10);
    const auto num = number<unsigned long>(11);
    const auto turn_on = number<int>(12);
    mock().expectOneCall("ioperm")
        .withParameter("from", expected(from))
        .withParameter("num", expected(num))
        .withParameter("turn_on", expected(turn_on))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::ioperm(from, num, turn_on));
    mock().expectOneCall("ioperm").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::ioperm(from, num, turn_on));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, iopl) {
    mock_calls({"iopl"});
    const auto level = number<int>(10);
    mock().expectOneCall("iopl")
        .withParameter("level", expected(level))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::iopl(level));
    mock().expectOneCall("iopl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::iopl(level));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, kill) {
    mock_calls({"kill"});
    const auto pid = number<pid_t>(10);
    const auto sig = number<int>(11);
    mock().expectOneCall("kill")
        .withParameter("pid", expected(pid))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::kill(pid, sig));
    mock().expectOneCall("kill").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::kill(pid, sig));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, klogctl) {
    mock_calls({"klogctl"});
    const auto type = number<int>(10);
    Sample bufp{11};
    const auto size = number<int>(12);
    mock().expectOneCall("klogctl")
        .withParameter("type", expected(type))
        .withOutputParameterReturning("bufp", bufp.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::klogctl(type, bufp.as<char *>(), size));
    bufp.check_written();
    mock().expectOneCall("klogctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::klogctl(type, bufp.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, lchown) {
    mock_calls({"lchown"});
    const char* const path = "the path";
    const auto owner = number<uid_t>(11);
    const auto group = number<gid_t>(12);
    mock().expectOneCall("lchown")
        .withParameter("path", path)
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::lchown(path, owner, group));
    mock().expectOneCall("lchown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::lchown(path, owner, group));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, lgetxattr) {
    mock_calls({"lgetxattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    Sample value{12};
    const auto size = number<size_t>(2);
    mock().expectOneCall("lgetxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withOutputParameterReturning("value", value.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::lgetxattr(path, name, value.as<void *>(), size));
    value.check_written();
    mock().expectOneCall("lgetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::lgetxattr(path, name, value.as<void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, link) {
    mock_calls({"link"});
    const char* const oldpath = "the oldpath";
    const char* const newpath = "the newpath";
    mock().expectOneCall("link")
        .withParameter("oldpath", oldpath)
        .withParameter("newpath", newpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::link(oldpath, newpath));
    mock().expectOneCall("link").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::link(oldpath, newpath));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, linkat) {
    mock_calls({"linkat"});
    const auto olddirfd = number<int>(10);
    const char* const oldpath = "the oldpath";
    const auto newdirfd = number<int>(12);
    const char* const newpath = "the newpath";
    const auto flags = number<int>(14);
    mock().expectOneCall("linkat")
        .withParameter("olddirfd", expected(olddirfd))
        .withParameter("oldpath", oldpath)
        .withParameter("newdirfd", expected(newdirfd))
        .withParameter("newpath", newpath)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::linkat(olddirfd, oldpath, newdirfd, newpath, flags));
    mock().expectOneCall("linkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::linkat(olddirfd, oldpath, newdirfd, newpath, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, listen) {
    mock_calls({"listen"});
    const auto sockfd = number<int>(10);
    const auto backlog = number<int>(11);
    mock().expectOneCall("listen")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("backlog", expected(backlog))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::listen(sockfd, backlog));
    mock().expectOneCall("listen").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::listen(sockfd, backlog));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, listxattr) {
    mock_calls({"listxattr"});
    const char* const path = "the path";
    Sample list{11};
    const auto size = number<size_t>(12);
    mock().expectOneCall("listxattr")
        .withParameter("path", path)
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::listxattr(path, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("listxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::listxattr(path, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, llistxattr) {
    mock_calls({"llistxattr"});
    const char* const path = "the path";
    Sample list{11};
    const auto size = number<size_t>(12);
    mock().expectOneCall("llistxattr")
        .withParameter("path", path)
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::llistxattr(path, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("llistxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::llistxattr(path, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, lremovexattr) {
    mock_calls({"lremovexattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    mock().expectOneCall("lremovexattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::lremovexattr(path, name));
    mock().expectOneCall("lremovexattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::lremovexattr(path, name));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, lseek) {
    mock_calls({"lseek"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto whence = number<int>(12);
    mock().expectOneCall("lseek")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("whence", expected(whence))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::lseek(fd, offset, whence));
    mock().expectOneCall("lseek").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::lseek(fd, offset, whence));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, lsetxattr) {
    mock_calls({"lsetxattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    Sample value{12};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(14);
    mock().expectOneCall("lsetxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withParameter("value", value.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::lsetxattr(path, name, value.as<const void *>(), size, flags));
    mock().expectOneCall("lsetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::lsetxattr(path, name, value.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 33)
TEST(EveryFunction, lstat) {
    mock_calls({"lstat"});
    const char* const path = "the path";
    Sample statbuf{11};
    mock().expectOneCall("lstat")
        .withParameter("path", path)
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::lstat(path, statbuf.as<struct stat *>()));
    statbuf.check_written();
    mock().expectOneCall("lstat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::lstat(path, statbuf.as<struct stat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, madvise) {
    mock_calls({"madvise"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto advice = number<int>(12);
    mock().expectOneCall("madvise")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("advice", expected(advice))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::madvise(addr.as<void *>(), size, advice));
    mock().expectOneCall("madvise").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::madvise(addr.as<void *>(), size, advice));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, memfd_create) {
    mock_calls({"memfd_create"});
    const char* const name = "the name";
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("memfd_create")
        .withParameter("name", name)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::memfd_create(name, flags));
    mock().expectOneCall("memfd_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::memfd_create(name, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mincore) {
    mock_calls({"mincore"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    Sample vec{12};
    mock().expectOneCall("mincore")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .withOutputParameterReturning("vec", vec.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mincore(addr.as<void *>(), length, vec.as<unsigned char *>()));
    vec.check_written();
    mock().expectOneCall("mincore").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mincore(addr.as<void *>(), length, vec.as<unsigned char *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mkdir) {
    mock_calls({"mkdir"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("mkdir")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mkdir(path, mode));
    mock().expectOneCall("mkdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mkdir(path, mode));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mkdirat) {
    mock_calls({"mkdirat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto mode = number<mode_t>(12);
    mock().expectOneCall("mkdirat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mkdirat(dirfd, path, mode));
    mock().expectOneCall("mkdirat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mkdirat(dirfd, path, mode));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 33)
TEST(EveryFunction, mknod) {
    mock_calls({"mknod"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    const auto dev = number<dev_t>(12);
    mock().expectOneCall("mknod")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .withParameter("dev", expected(dev))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mknod(path, mode, dev));
    mock().expectOneCall("mknod").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mknod(path, mode, dev));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 33)
TEST(EveryFunction, mknodat) {
    mock_calls({"mknodat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto mode = number<mode_t>(12);
    const auto dev = number<dev_t>(13);
    mock().expectOneCall("mknodat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .withParameter("dev", expected(dev))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mknodat(dirfd, path, mode, dev));
    mock().expectOneCall("mknodat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mknodat(dirfd, path, mode, dev));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, mlock) {
    mock_calls({"mlock"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    mock().expectOneCall("mlock")
        .withParameter("addr", static_cast<const void*>(addr.place()))
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mlock(addr.as<const void *>(), size));
    mock().expectOneCall("mlock").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mlock(addr.as<const void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mlock2) {
    mock_calls({"mlock2"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("mlock2")
        .withParameter("addr", static_cast<const void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mlock2(addr.as<const void *>(), size, flags));
    mock().expectOneCall("mlock2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mlock2(addr.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mlockall) {
    mock_calls({"mlockall"});
    const auto flags = number<int>(10);
    mock().expectOneCall("mlockall")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mlockall(flags));
    mock().expectOneCall("mlockall").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mlockall(flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mmap) {
    mock_calls({"mmap"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    const auto prot = number<int>(12);
    const auto flags = number<int>(13);
    const auto fd = number<int>(14);
    const auto offset = number<off_t>(15);
    mock().expectOneCall("mmap")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .withParameter("prot", expected(prot))
        .withParameter("flags", expected(flags))
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .andReturnValue(somewhere());
    POINTERS_EQUAL(somewhere(), reinterpret_cast<void*>(::mmap(addr.as<void *>(), length, prot, flags, fd, offset)));
    mock().expectOneCall("mmap").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    POINTERS_EQUAL(reinterpret_cast<void*>(-1), reinterpret_cast<void*>(::mmap(addr.as<void *>(), length, prot, flags, fd, offset)));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mount) {
    mock_calls({"mount"});
    const char* const source = "the source";
    const char* const target = "the target";
    const char* const filesystemtype = "the filesystemtype";
    const auto mountflags = number<unsigned long>(13);
    Sample data{14};
    mock().expectOneCall("mount")
        .withParameter("source", source)
        .withParameter("target", target)
        .withParameter("filesystemtype", filesystemtype)
        .withParameter("mountflags", expected(mountflags))
        .withParameter("data", static_cast<const void*>(data.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mount(source, target, filesystemtype, mountflags, data.as<const void *>()));
    mock().expectOneCall("mount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mount(source, target, filesystemtype, mountflags, data.as<const void *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, mount_setattr) {
    mock_calls({"mount_setattr"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<unsigned int>(12);
    Sample attr{13};
    const auto size = number<size_t>(2);
    mock().expectOneCall("mount_setattr")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .withParameter("attr", attr.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mount_setattr(dirfd, path, flags, attr.as<struct mount_attr *>(), size));
    mock().expectOneCall("mount_setattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mount_setattr(dirfd, path, flags, attr.as<struct mount_attr *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, move_mount) {
    mock_calls({"move_mount"});
    const auto from_dirfd = number<int>(10);
    const char* const from_path = "the from_path";
    const auto to_dirfd = number<int>(12);
    const char* const to_path = "the to_path";
    const auto flags = number<unsigned int>(14);
    mock().expectOneCall("move_mount")
        .withParameter("from_dirfd", expected(from_dirfd))
        .withParameter("from_path", from_path)
        .withParameter("to_dirfd", expected(to_dirfd))
        .withParameter("to_path", to_path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::move_mount(from_dirfd, from_path, to_dirfd, to_path, flags));
    mock().expectOneCall("move_mount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::move_mount(from_dirfd, from_path, to_dirfd, to_path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, mprotect) {
    mock_calls({"mprotect"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto prot = number<int>(12);
    mock().expectOneCall("mprotect")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("prot", expected(prot))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mprotect(addr.as<void *>(), size, prot));
    mock().expectOneCall("mprotect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mprotect(addr.as<void *>(), size, prot));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_close) {
    mock_calls({"mq_close"});
    const auto mqdes = number<mqd_t>(10);
    mock().expectOneCall("mq_close")
        .withParameter("mqdes", expected(mqdes))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_close(mqdes));
    mock().expectOneCall("mq_close").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_close(mqdes));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_getattr) {
    mock_calls({"mq_getattr"});
    const auto mqdes = number<mqd_t>(10);
    Sample attr{11};
    mock().expectOneCall("mq_getattr")
        .withParameter("mqdes", expected(mqdes))
        .withOutputParameterReturning("attr", attr.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_getattr(mqdes, attr.as<struct mq_attr *>()));
    attr.check_written();
    mock().expectOneCall("mq_getattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_getattr(mqdes, attr.as<struct mq_attr *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_notify) {
    mock_calls({"mq_notify"});
    const auto mqdes = number<mqd_t>(10);
    Sample sevp{11};
    mock().expectOneCall("mq_notify")
        .withParameter("mqdes", expected(mqdes))
        .withParameter("sevp", sevp.before(), sizeof(std::remove_pointer_t<const struct sigevent *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_notify(mqdes, sevp.as<const struct sigevent *>()));
    mock().expectOneCall("mq_notify").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_notify(mqdes, sevp.as<const struct sigevent *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_setattr) {
    mock_calls({"mq_setattr"});
    const auto mqdes = number<mqd_t>(10);
    Sample newattr{11};
    Sample oldattr{12};
    mock().expectOneCall("mq_setattr")
        .withParameter("mqdes", expected(mqdes))
        .withParameter("newattr", newattr.before(), sizeof(std::remove_pointer_t<const struct mq_attr *>))
        .withOutputParameterReturning("oldattr", oldattr.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_setattr(mqdes, newattr.as<const struct mq_attr *>(), oldattr.as<struct mq_attr *>()));
    oldattr.check_written();
    mock().expectOneCall("mq_setattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_setattr(mqdes, newattr.as<const struct mq_attr *>(), oldattr.as<struct mq_attr *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_timedreceive) {
    mock_calls({"mq_timedreceive"});
    const auto mqdes = number<mqd_t>(10);
    Sample msg_ptr{11};
    const auto msg_len = number<size_t>(2);
    Sample msg_prio{13};
    Sample abs_timeout{14};
    mock().expectOneCall("mq_timedreceive")
        .withParameter("mqdes", expected(mqdes))
        .withOutputParameterReturning("msg_ptr", msg_ptr.after(), Sample::size)
        .withParameter("msg_len", expected(msg_len))
        .withOutputParameterReturning("msg_prio", msg_prio.after(), Sample::size)
        .withParameter("abs_timeout", abs_timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_timedreceive(mqdes, msg_ptr.as<char *>(), msg_len, msg_prio.as<unsigned int *>(), abs_timeout.as<const struct timespec *>()));
    msg_ptr.check_written();
    msg_prio.check_written();
    mock().expectOneCall("mq_timedreceive").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_timedreceive(mqdes, msg_ptr.as<char *>(), msg_len, msg_prio.as<unsigned int *>(), abs_timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_timedsend) {
    mock_calls({"mq_timedsend"});
    const auto mqdes = number<mqd_t>(10);
    Sample msg_ptr{11};
    const auto msg_len = number<size_t>(2);
    const auto msg_prio = number<unsigned int>(13);
    Sample abs_timeout{14};
    mock().expectOneCall("mq_timedsend")
        .withParameter("mqdes", expected(mqdes))
        .withParameter("msg_ptr", msg_ptr.before(), msg_len)
        .withParameter("msg_len", expected(msg_len))
        .withParameter("msg_prio", expected(msg_prio))
        .withParameter("abs_timeout", abs_timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_timedsend(mqdes, msg_ptr.as<const char *>(), msg_len, msg_prio, abs_timeout.as<const struct timespec *>()));
    mock().expectOneCall("mq_timedsend").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_timedsend(mqdes, msg_ptr.as<const char *>(), msg_len, msg_prio, abs_timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, mq_unlink) {
    mock_calls({"mq_unlink"});
    const char* const name = "the name";
    mock().expectOneCall("mq_unlink")
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::mq_unlink(name));
    mock().expectOneCall("mq_unlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::mq_unlink(name));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, msgctl) {
    mock_calls({"msgctl"});
    const auto msqid = number<int>(10);
    const auto op = number<int>(11);
    Sample buf{12};
    mock().expectOneCall("msgctl")
        .withParameter("msqid", expected(msqid))
        .withParameter("op", expected(op))
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct msqid_ds *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::msgctl(msqid, op, buf.as<struct msqid_ds *>()));
    buf.check_written();
    mock().expectOneCall("msgctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::msgctl(msqid, op, buf.as<struct msqid_ds *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, msgget) {
    mock_calls({"msgget"});
    const auto key = number<key_t>(10);
    const auto msgflg = number<int>(11);
    mock().expectOneCall("msgget")
        .withParameter("key", expected(key))
        .withParameter("msgflg", expected(msgflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::msgget(key, msgflg));
    mock().expectOneCall("msgget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::msgget(key, msgflg));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, msgrcv) {
    mock_calls({"msgrcv"});
    const auto msqid = number<int>(10);
    Sample msgp{11};
    const auto msgsz = number<size_t>(2);
    const auto msgtyp = number<long>(13);
    const auto msgflg = number<int>(14);
    mock().expectOneCall("msgrcv")
        .withParameter("msqid", expected(msqid))
        .withOutputParameterReturning("msgp", msgp.after(), Sample::size)
        .withParameter("msgsz", expected(msgsz))
        .withParameter("msgtyp", expected(msgtyp))
        .withParameter("msgflg", expected(msgflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::msgrcv(msqid, msgp.as<void *>(), msgsz, msgtyp, msgflg));
    msgp.check_written();
    mock().expectOneCall("msgrcv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::msgrcv(msqid, msgp.as<void *>(), msgsz, msgtyp, msgflg));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, msgsnd) {
    mock_calls({"msgsnd"});
    const auto msqid = number<int>(10);
    Sample msgp{11};
    const auto msgsz = number<size_t>(2);
    const auto msgflg = number<int>(13);
    mock().expectOneCall("msgsnd")
        .withParameter("msqid", expected(msqid))
        .withParameter("msgp", msgp.before(), msgsz)
        .withParameter("msgsz", expected(msgsz))
        .withParameter("msgflg", expected(msgflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::msgsnd(msqid, msgp.as<const void *>(), msgsz, msgflg));
    mock().expectOneCall("msgsnd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::msgsnd(msqid, msgp.as<const void *>(), msgsz, msgflg));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, msync) {
    mock_calls({"msync"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    const auto flags = number<int>(12);
    mock().expectOneCall("msync")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::msync(addr.as<void *>(), length, flags));
    mock().expectOneCall("msync").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::msync(addr.as<void *>(), length, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, munlock) {
    mock_calls({"munlock"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    mock().expectOneCall("munlock")
        .withParameter("addr", static_cast<const void*>(addr.place()))
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::munlock(addr.as<const void *>(), size));
    mock().expectOneCall("munlock").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::munlock(addr.as<const void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, munlockall) {
    mock_calls({"munlockall"});
    mock().expectOneCall("munlockall")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::munlockall());
    mock().expectOneCall("munlockall").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::munlockall());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, munmap) {
    mock_calls({"munmap"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    mock().expectOneCall("munmap")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::munmap(addr.as<void *>(), length));
    mock().expectOneCall("munmap").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::munmap(addr.as<void *>(), length));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, name_to_handle_at) {
    mock_calls({"name_to_handle_at"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample handle{12};
    Sample mount_id{13};
    const auto flags = number<int>(14);
    mock().expectOneCall("name_to_handle_at")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("handle", handle.before(), sizeof(std::remove_pointer_t<struct file_handle *>))
        .withOutputParameterReturning("handle", handle.after(), Sample::size)
        .withOutputParameterReturning("mount_id", mount_id.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::name_to_handle_at(dirfd, path, handle.as<struct file_handle *>(), mount_id.as<int *>(), flags));
    handle.check_written();
    mount_id.check_written();
    mock().expectOneCall("name_to_handle_at").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::name_to_handle_at(dirfd, path, handle.as<struct file_handle *>(), mount_id.as<int *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, nanosleep) {
    mock_calls({"nanosleep"});
    Sample duration{10};
    Sample rem{11};
    mock().expectOneCall("nanosleep")
        .withParameter("duration", duration.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withOutputParameterReturning("rem", rem.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::nanosleep(duration.as<const struct timespec *>(), rem.as<struct timespec *>()));
    rem.check_written();
    mock().expectOneCall("nanosleep").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::nanosleep(duration.as<const struct timespec *>(), rem.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, nice) {
    mock_calls({"nice"});
    const auto inc = number<int>(10);
    mock().expectOneCall("nice")
        .withParameter("inc", expected(inc))
        .andReturnValue(7);
    LONGS_EQUAL(13, ::nice(inc));
    mock().expectOneCall("nice").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::nice(inc));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, ntp_adjtime) {
    mock_calls({"ntp_adjtime"});
    Sample buf{10};
    mock().expectOneCall("ntp_adjtime")
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct timex *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::ntp_adjtime(buf.as<struct timex *>()));
    buf.check_written();
    mock().expectOneCall("ntp_adjtime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::ntp_adjtime(buf.as<struct timex *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, open_by_handle_at) {
    mock_calls({"open_by_handle_at"});
    const auto mount_fd = number<int>(10);
    Sample handle{11};
    const auto flags = number<int>(12);
    mock().expectOneCall("open_by_handle_at")
        .withParameter("mount_fd", expected(mount_fd))
        .withParameter("handle", handle.before(), sizeof(std::remove_pointer_t<struct file_handle *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::open_by_handle_at(mount_fd, handle.as<struct file_handle *>(), flags));
    mock().expectOneCall("open_by_handle_at").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::open_by_handle_at(mount_fd, handle.as<struct file_handle *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, open_tree) {
    mock_calls({"open_tree"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("open_tree")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::open_tree(dirfd, path, flags));
    mock().expectOneCall("open_tree").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::open_tree(dirfd, path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 43)
TEST(EveryFunction, openat2) {
    mock_calls({"openat2"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample how{12};
    const auto size = number<size_t>(2);
    mock().expectOneCall("openat2")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("how", how.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::openat2(dirfd, path, how.as<const struct open_how *>(), size));
    mock().expectOneCall("openat2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::openat2(dirfd, path, how.as<const struct open_how *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, pause) {
    mock_calls({"pause"});
    mock().expectOneCall("pause")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pause());
    mock().expectOneCall("pause").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pause());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, personality) {
    mock_calls({"personality"});
    const auto persona = number<unsigned long>(10);
    mock().expectOneCall("personality")
        .withParameter("persona", expected(persona))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::personality(persona));
    mock().expectOneCall("personality").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::personality(persona));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, pidfd_getfd) {
    mock_calls({"pidfd_getfd"});
    const auto pidfd = number<int>(10);
    const auto targetfd = number<int>(11);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("pidfd_getfd")
        .withParameter("pidfd", expected(pidfd))
        .withParameter("targetfd", expected(targetfd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pidfd_getfd(pidfd, targetfd, flags));
    mock().expectOneCall("pidfd_getfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pidfd_getfd(pidfd, targetfd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, pidfd_open) {
    mock_calls({"pidfd_open"});
    const auto pid = number<pid_t>(10);
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("pidfd_open")
        .withParameter("pid", expected(pid))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pidfd_open(pid, flags));
    mock().expectOneCall("pidfd_open").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pidfd_open(pid, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, pidfd_send_signal) {
    mock_calls({"pidfd_send_signal"});
    const auto pidfd = number<int>(10);
    const auto sig = number<int>(11);
    Sample info{12};
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("pidfd_send_signal")
        .withParameter("pidfd", expected(pidfd))
        .withParameter("sig", expected(sig))
        .withParameter("info", info.before(), sizeof(std::remove_pointer_t<siginfo_t *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pidfd_send_signal(pidfd, sig, info.as<siginfo_t *>(), flags));
    mock().expectOneCall("pidfd_send_signal").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pidfd_send_signal(pidfd, sig, info.as<siginfo_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, pipe) {
    mock_calls({"pipe"});
    Sample pipefd{10};
    mock().expectOneCall("pipe")
        .withOutputParameterReturning("pipefd", pipefd.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pipe(pipefd.as<int *>()));
    pipefd.check_written();
    mock().expectOneCall("pipe").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pipe(pipefd.as<int *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pipe2) {
    mock_calls({"pipe2"});
    Sample pipefd{10};
    const auto flags = number<int>(11);
    mock().expectOneCall("pipe2")
        .withOutputParameterReturning("pipefd", pipefd.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pipe2(pipefd.as<int *>(), flags));
    pipefd.check_written();
    mock().expectOneCall("pipe2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pipe2(pipefd.as<int *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pkey_alloc) {
    mock_calls({"pkey_alloc"});
    const auto flags = number<unsigned int>(10);
    const auto access_rights = number<unsigned int>(11);
    mock().expectOneCall("pkey_alloc")
        .withParameter("flags", expected(flags))
        .withParameter("access_rights", expected(access_rights))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pkey_alloc(flags, access_rights));
    mock().expectOneCall("pkey_alloc").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pkey_alloc(flags, access_rights));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pkey_free) {
    mock_calls({"pkey_free"});
    const auto pkey = number<int>(10);
    mock().expectOneCall("pkey_free")
        .withParameter("pkey", expected(pkey))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pkey_free(pkey));
    mock().expectOneCall("pkey_free").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pkey_free(pkey));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pkey_mprotect) {
    mock_calls({"pkey_mprotect"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto prot = number<int>(12);
    const auto pkey = number<int>(13);
    mock().expectOneCall("pkey_mprotect")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("prot", expected(prot))
        .withParameter("pkey", expected(pkey))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pkey_mprotect(addr.as<void *>(), size, prot, pkey));
    mock().expectOneCall("pkey_mprotect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pkey_mprotect(addr.as<void *>(), size, prot, pkey));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, poll) {
    mock_calls({"poll"});
    Sample fds{10};
    const auto nfds = number<nfds_t>(2);
    const auto timeout = number<int>(12);
    mock().expectOneCall("poll")
        .withParameter("fds", fds.before(), static_cast<std::size_t>(nfds) * sizeof(std::remove_pointer_t<struct pollfd *>))
        .withOutputParameterReturning("fds", fds.after(), Sample::size)
        .withParameter("nfds", expected(nfds))
        .withParameter("timeout", expected(timeout))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::poll(fds.as<struct pollfd *>(), nfds, timeout));
    fds.check_written();
    mock().expectOneCall("poll").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::poll(fds.as<struct pollfd *>(), nfds, timeout));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, posix_fadvise) {
    mock_calls({"posix_fadvise"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto size = number<off_t>(12);
    const auto advice = number<int>(13);
    mock().expectOneCall("posix_fadvise")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("size", expected(size))
        .withParameter("advice", expected(advice))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::posix_fadvise(fd, offset, size, advice));
    mock().expectOneCall("posix_fadvise").ignoreOtherParameters().andReturnValue(-EPERM);
    LONGS_EQUAL(EPERM, ::posix_fadvise(fd, offset, size, advice));
}

TEST(EveryFunction, ppoll) {
    mock_calls({"ppoll"});
    Sample fds{10};
    const auto nfds = number<nfds_t>(2);
    Sample tmo_p{12};
    Sample sigmask{13};
    mock().expectOneCall("ppoll")
        .withParameter("fds", fds.before(), static_cast<std::size_t>(nfds) * sizeof(std::remove_pointer_t<struct pollfd *>))
        .withOutputParameterReturning("fds", fds.after(), Sample::size)
        .withParameter("nfds", expected(nfds))
        .withParameter("tmo_p", tmo_p.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withParameter("sigmask", sigmask.before(), _NSIG / 8)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::ppoll(fds.as<struct pollfd *>(), nfds, tmo_p.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    fds.check_written();
    mock().expectOneCall("ppoll").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::ppoll(fds.as<struct pollfd *>(), nfds, tmo_p.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pread) {
    mock_calls({"pread"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    const auto offset = number<off_t>(13);
    mock().expectOneCall("pread")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("count", expected(count))
        .withParameter("offset", expected(offset))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pread(fd, buf.as<void *>(), count, offset));
    buf.check_written();
    mock().expectOneCall("pread").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pread(fd, buf.as<void *>(), count, offset));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, preadv) {
    mock_calls({"preadv"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    const auto offset = number<off_t>(13);
    mock().expectOneCall("preadv")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .withParameter("offset", expected(offset))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::preadv(fd, iov.as<const struct iovec *>(), iovcnt, offset));
    mock().expectOneCall("preadv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::preadv(fd, iov.as<const struct iovec *>(), iovcnt, offset));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, preadv2) {
    mock_calls({"preadv2"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    const auto offset = number<off_t>(13);
    const auto flags = number<int>(14);
    mock().expectOneCall("preadv2")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .withParameter("offset", expected(offset))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::preadv2(fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    mock().expectOneCall("preadv2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::preadv2(fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, prlimit) {
    mock_calls({"prlimit"});
    const auto pid = number<pid_t>(10);
    const auto resource = number<enum __rlimit_resource>(11);
    Sample new_limit{12};
    Sample old_limit{13};
    mock().expectOneCall("prlimit")
        .withParameter("pid", expected(pid))
        .withParameter("resource", expected(resource))
        .withParameter("new_limit", new_limit.before(), sizeof(std::remove_pointer_t<const struct rlimit *>))
        .withOutputParameterReturning("old_limit", old_limit.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::prlimit(pid, resource, new_limit.as<const struct rlimit *>(), old_limit.as<struct rlimit *>()));
    old_limit.check_written();
    mock().expectOneCall("prlimit").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::prlimit(pid, resource, new_limit.as<const struct rlimit *>(), old_limit.as<struct rlimit *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 36)
TEST(EveryFunction, process_madvise) {
    mock_calls({"process_madvise"});
    const auto pidfd = number<int>(10);
    Sample iovec{11};
    const auto n = number<size_t>(2);
    const auto advice = number<int>(13);
    const auto flags = number<unsigned int>(14);
    mock().expectOneCall("process_madvise")
        .withParameter("pidfd", expected(pidfd))
        .withParameter("iovec", iovec.before(), static_cast<std::size_t>(n) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("n", expected(n))
        .withParameter("advice", expected(advice))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::process_madvise(pidfd, iovec.as<const struct iovec *>(), n, advice, flags));
    mock().expectOneCall("process_madvise").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::process_madvise(pidfd, iovec.as<const struct iovec *>(), n, advice, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, process_vm_readv) {
    mock_calls({"process_vm_readv"});
    const auto pid = number<pid_t>(10);
    Sample local_iov{11};
    const auto liovcnt = number<unsigned long>(2);
    Sample remote_iov{13};
    const auto riovcnt = number<unsigned long>(2);
    const auto flags = number<unsigned long>(15);
    mock().expectOneCall("process_vm_readv")
        .withParameter("pid", expected(pid))
        .withParameter("local_iov", local_iov.before(), static_cast<std::size_t>(liovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("liovcnt", expected(liovcnt))
        .withParameter("remote_iov", remote_iov.before(), static_cast<std::size_t>(riovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("riovcnt", expected(riovcnt))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::process_vm_readv(pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    mock().expectOneCall("process_vm_readv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::process_vm_readv(pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, process_vm_writev) {
    mock_calls({"process_vm_writev"});
    const auto pid = number<pid_t>(10);
    Sample local_iov{11};
    const auto liovcnt = number<unsigned long>(2);
    Sample remote_iov{13};
    const auto riovcnt = number<unsigned long>(2);
    const auto flags = number<unsigned long>(15);
    mock().expectOneCall("process_vm_writev")
        .withParameter("pid", expected(pid))
        .withParameter("local_iov", local_iov.before(), static_cast<std::size_t>(liovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("liovcnt", expected(liovcnt))
        .withParameter("remote_iov", remote_iov.before(), static_cast<std::size_t>(riovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("riovcnt", expected(riovcnt))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::process_vm_writev(pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    mock().expectOneCall("process_vm_writev").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::process_vm_writev(pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pselect) {
    mock_calls({"pselect"});
    const auto nfds = number<int>(10);
    Sample readfds{11};
    Sample writefds{12};
    Sample exceptfds{13};
    Sample timeout{14};
    Sample sigmask{15};
    mock().expectOneCall("pselect")
        .withParameter("nfds", expected(nfds))
        .withParameter("readfds", readfds.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("readfds", readfds.after(), Sample::size)
        .withParameter("writefds", writefds.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("writefds", writefds.after(), Sample::size)
        .withParameter("exceptfds", exceptfds.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("exceptfds", exceptfds.after(), Sample::size)
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withParameter("sigmask", sigmask.before(), _NSIG / 8)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pselect(nfds, readfds.as<fd_set *>(), writefds.as<fd_set *>(), exceptfds.as<fd_set *>(), timeout.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    readfds.check_written();
    writefds.check_written();
    exceptfds.check_written();
    mock().expectOneCall("pselect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pselect(nfds, readfds.as<fd_set *>(), writefds.as<fd_set *>(), exceptfds.as<fd_set *>(), timeout.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pthread_kill) {
    mock_calls({"pthread_kill"});
    const auto thread = number<pthread_t>(10);
    const auto sig = number<int>(11);
    mock().expectOneCall("pthread_kill")
        .withParameter("thread", expected(thread))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pthread_kill(thread, sig));
    mock().expectOneCall("pthread_kill").ignoreOtherParameters().andReturnValue(-EPERM);
    LONGS_EQUAL(EPERM, ::pthread_kill(thread, sig));
}

TEST(EveryFunction, pthread_sigmask) {
    mock_calls({"pthread_sigmask"});
    const auto how = number<int>(10);
    Sample set{11};
    Sample oldset{12};
    mock().expectOneCall("pthread_sigmask")
        .withParameter("how", expected(how))
        .withParameter("set", set.before(), _NSIG / 8)
        .withOutputParameterReturning("oldset", oldset.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pthread_sigmask(how, set.as<const sigset_t *>(), oldset.as<sigset_t *>()));
    oldset.check_written();
    mock().expectOneCall("pthread_sigmask").ignoreOtherParameters().andReturnValue(-EPERM);
    LONGS_EQUAL(EPERM, ::pthread_sigmask(how, set.as<const sigset_t *>(), oldset.as<sigset_t *>()));
}

TEST(EveryFunction, pwrite) {
    mock_calls({"pwrite"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    const auto offset = number<off_t>(13);
    mock().expectOneCall("pwrite")
        .withParameter("fd", expected(fd))
        .withParameter("buf", buf.before(), count)
        .withParameter("count", expected(count))
        .withParameter("offset", expected(offset))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pwrite(fd, buf.as<const void *>(), count, offset));
    mock().expectOneCall("pwrite").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pwrite(fd, buf.as<const void *>(), count, offset));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pwritev) {
    mock_calls({"pwritev"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    const auto offset = number<off_t>(13);
    mock().expectOneCall("pwritev")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .withParameter("offset", expected(offset))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pwritev(fd, iov.as<const struct iovec *>(), iovcnt, offset));
    mock().expectOneCall("pwritev").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pwritev(fd, iov.as<const struct iovec *>(), iovcnt, offset));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, pwritev2) {
    mock_calls({"pwritev2"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    const auto offset = number<off_t>(13);
    const auto flags = number<int>(14);
    mock().expectOneCall("pwritev2")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .withParameter("offset", expected(offset))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::pwritev2(fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    mock().expectOneCall("pwritev2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::pwritev2(fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, quotactl) {
    mock_calls({"quotactl"});
    const auto op = number<int>(10);
    const char* const special = "the special";
    const auto id = number<int>(12);
    Sample addr{13};
    mock().expectOneCall("quotactl")
        .withParameter("op", expected(op))
        .withParameter("special", special)
        .withParameter("id", expected(id))
        .withParameter("addr", static_cast<void*>(addr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::quotactl(op, special, id, addr.as<caddr_t>()));
    mock().expectOneCall("quotactl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::quotactl(op, special, id, addr.as<caddr_t>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, read) {
    mock_calls({"read"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    mock().expectOneCall("read")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::read(fd, buf.as<void *>(), count));
    buf.check_written();
    mock().expectOneCall("read").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::read(fd, buf.as<void *>(), count));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, readahead) {
    mock_calls({"readahead"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto count = number<size_t>(12);
    mock().expectOneCall("readahead")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::readahead(fd, offset, count));
    mock().expectOneCall("readahead").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::readahead(fd, offset, count));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, readlink) {
    mock_calls({"readlink"});
    const char* const path = "the path";
    Sample buf{11};
    const auto bufsiz = number<size_t>(2);
    mock().expectOneCall("readlink")
        .withParameter("path", path)
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("bufsiz", expected(bufsiz))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::readlink(path, buf.as<char *>(), bufsiz));
    buf.check_written();
    mock().expectOneCall("readlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::readlink(path, buf.as<char *>(), bufsiz));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, readlinkat) {
    mock_calls({"readlinkat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample buf{12};
    const auto bufsiz = number<size_t>(2);
    mock().expectOneCall("readlinkat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("bufsiz", expected(bufsiz))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::readlinkat(dirfd, path, buf.as<char *>(), bufsiz));
    buf.check_written();
    mock().expectOneCall("readlinkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::readlinkat(dirfd, path, buf.as<char *>(), bufsiz));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, readv) {
    mock_calls({"readv"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    mock().expectOneCall("readv")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::readv(fd, iov.as<const struct iovec *>(), iovcnt));
    mock().expectOneCall("readv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::readv(fd, iov.as<const struct iovec *>(), iovcnt));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, reboot) {
    mock_calls({"reboot"});
    const auto op = number<int>(10);
    mock().expectOneCall("reboot")
        .withParameter("op", expected(op))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::reboot(op));
    mock().expectOneCall("reboot").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::reboot(op));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, recv) {
    mock_calls({"recv"});
    const auto sockfd = number<int>(10);
    Sample buf{11};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(13);
    mock().expectOneCall("recv")
        .withParameter("sockfd", expected(sockfd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::recv(sockfd, buf.as<void *>(), size, flags));
    buf.check_written();
    mock().expectOneCall("recv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::recv(sockfd, buf.as<void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, recvfrom) {
    mock_calls({"recvfrom"});
    const auto sockfd = number<int>(10);
    Sample buf{11};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(13);
    Sample src_addr{14};
    Sample addrlen{15};
    mock().expectOneCall("recvfrom")
        .withParameter("sockfd", expected(sockfd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .withOutputParameterReturning("src_addr", src_addr.after(), Sample::size)
        .withParameter("addrlen", addrlen.before(), sizeof(std::remove_pointer_t<socklen_t *>))
        .withOutputParameterReturning("addrlen", addrlen.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::recvfrom(sockfd, buf.as<void *>(), size, flags, src_addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    buf.check_written();
    src_addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("recvfrom").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::recvfrom(sockfd, buf.as<void *>(), size, flags, src_addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, recvmmsg) {
    mock_calls({"recvmmsg"});
    const auto sockfd = number<int>(10);
    Sample msgvec{11};
    const auto n = number<unsigned int>(2);
    const auto flags = number<int>(13);
    Sample timeout{14};
    mock().expectOneCall("recvmmsg")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("msgvec", msgvec.before(), static_cast<std::size_t>(n) * sizeof(std::remove_pointer_t<struct mmsghdr *>))
        .withOutputParameterReturning("msgvec", msgvec.after(), Sample::size)
        .withParameter("n", expected(n))
        .withParameter("flags", expected(flags))
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<struct timespec *>))
        .withOutputParameterReturning("timeout", timeout.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::recvmmsg(sockfd, msgvec.as<struct mmsghdr *>(), n, flags, timeout.as<struct timespec *>()));
    msgvec.check_written();
    timeout.check_written();
    mock().expectOneCall("recvmmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::recvmmsg(sockfd, msgvec.as<struct mmsghdr *>(), n, flags, timeout.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, recvmsg) {
    mock_calls({"recvmsg"});
    const auto sockfd = number<int>(10);
    Sample msg{11};
    const auto flags = number<int>(12);
    mock().expectOneCall("recvmsg")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("msg", msg.before(), sizeof(std::remove_pointer_t<struct msghdr *>))
        .withOutputParameterReturning("msg", msg.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::recvmsg(sockfd, msg.as<struct msghdr *>(), flags));
    msg.check_written();
    mock().expectOneCall("recvmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::recvmsg(sockfd, msg.as<struct msghdr *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, remap_file_pages) {
    mock_calls({"remap_file_pages"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto prot = number<int>(12);
    const auto pgoff = number<size_t>(13);
    const auto flags = number<int>(14);
    mock().expectOneCall("remap_file_pages")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("prot", expected(prot))
        .withParameter("pgoff", expected(pgoff))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::remap_file_pages(addr.as<void *>(), size, prot, pgoff, flags));
    mock().expectOneCall("remap_file_pages").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::remap_file_pages(addr.as<void *>(), size, prot, pgoff, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, removexattr) {
    mock_calls({"removexattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    mock().expectOneCall("removexattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::removexattr(path, name));
    mock().expectOneCall("removexattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::removexattr(path, name));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, rename) {
    mock_calls({"rename"});
    const char* const oldpath = "the oldpath";
    const char* const newpath = "the newpath";
    mock().expectOneCall("rename")
        .withParameter("oldpath", oldpath)
        .withParameter("newpath", newpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::rename(oldpath, newpath));
    mock().expectOneCall("rename").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::rename(oldpath, newpath));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, renameat) {
    mock_calls({"renameat"});
    const auto olddirfd = number<int>(10);
    const char* const oldpath = "the oldpath";
    const auto newdirfd = number<int>(12);
    const char* const newpath = "the newpath";
    mock().expectOneCall("renameat")
        .withParameter("olddirfd", expected(olddirfd))
        .withParameter("oldpath", oldpath)
        .withParameter("newdirfd", expected(newdirfd))
        .withParameter("newpath", newpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::renameat(olddirfd, oldpath, newdirfd, newpath));
    mock().expectOneCall("renameat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::renameat(olddirfd, oldpath, newdirfd, newpath));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, renameat2) {
    mock_calls({"renameat2"});
    const auto olddirfd = number<int>(10);
    const char* const oldpath = "the oldpath";
    const auto newdirfd = number<int>(12);
    const char* const newpath = "the newpath";
    const auto flags = number<unsigned int>(14);
    mock().expectOneCall("renameat2")
        .withParameter("olddirfd", expected(olddirfd))
        .withParameter("oldpath", oldpath)
        .withParameter("newdirfd", expected(newdirfd))
        .withParameter("newpath", newpath)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::renameat2(olddirfd, oldpath, newdirfd, newpath, flags));
    mock().expectOneCall("renameat2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::renameat2(olddirfd, oldpath, newdirfd, newpath, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, rmdir) {
    mock_calls({"rmdir"});
    const char* const path = "the path";
    mock().expectOneCall("rmdir")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::rmdir(path));
    mock().expectOneCall("rmdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::rmdir(path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sbrk) {
    mock_calls({"sbrk"});
    const auto increment = number<intptr_t>(10);
    mock().expectOneCall("sbrk")
        .withParameter("increment", expected(increment))
        .andReturnValue(somewhere());
    POINTERS_EQUAL(somewhere(), reinterpret_cast<void*>(::sbrk(increment)));
    mock().expectOneCall("sbrk").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    POINTERS_EQUAL(reinterpret_cast<void*>(-1), reinterpret_cast<void*>(::sbrk(increment)));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_get_priority_max) {
    mock_calls({"sched_get_priority_max"});
    const auto policy = number<int>(10);
    mock().expectOneCall("sched_get_priority_max")
        .withParameter("policy", expected(policy))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_get_priority_max(policy));
    mock().expectOneCall("sched_get_priority_max").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_get_priority_max(policy));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_get_priority_min) {
    mock_calls({"sched_get_priority_min"});
    const auto policy = number<int>(10);
    mock().expectOneCall("sched_get_priority_min")
        .withParameter("policy", expected(policy))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_get_priority_min(policy));
    mock().expectOneCall("sched_get_priority_min").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_get_priority_min(policy));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_getaffinity) {
    mock_calls({"sched_getaffinity"});
    const auto pid = number<pid_t>(10);
    const auto cpusetsize = number<size_t>(11);
    Sample mask{12};
    mock().expectOneCall("sched_getaffinity")
        .withParameter("pid", expected(pid))
        .withParameter("cpusetsize", expected(cpusetsize))
        .withOutputParameterReturning("mask", mask.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_getaffinity(pid, cpusetsize, mask.as<cpu_set_t *>()));
    mask.check_written();
    mock().expectOneCall("sched_getaffinity").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_getaffinity(pid, cpusetsize, mask.as<cpu_set_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 41)
TEST(EveryFunction, sched_getattr) {
    mock_calls({"sched_getattr"});
    const auto pid = number<pid_t>(10);
    Sample attr{11};
    const auto size = number<unsigned int>(12);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("sched_getattr")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("attr", attr.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_getattr(pid, attr.as<struct sched_attr *>(), size, flags));
    attr.check_written();
    mock().expectOneCall("sched_getattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_getattr(pid, attr.as<struct sched_attr *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, sched_getparam) {
    mock_calls({"sched_getparam"});
    const auto pid = number<pid_t>(10);
    Sample param{11};
    mock().expectOneCall("sched_getparam")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("param", param.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_getparam(pid, param.as<struct sched_param *>()));
    param.check_written();
    mock().expectOneCall("sched_getparam").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_getparam(pid, param.as<struct sched_param *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_getscheduler) {
    mock_calls({"sched_getscheduler"});
    const auto pid = number<pid_t>(10);
    mock().expectOneCall("sched_getscheduler")
        .withParameter("pid", expected(pid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_getscheduler(pid));
    mock().expectOneCall("sched_getscheduler").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_getscheduler(pid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_rr_get_interval) {
    mock_calls({"sched_rr_get_interval"});
    const auto pid = number<pid_t>(10);
    Sample tp{11};
    mock().expectOneCall("sched_rr_get_interval")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("tp", tp.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_rr_get_interval(pid, tp.as<struct timespec *>()));
    tp.check_written();
    mock().expectOneCall("sched_rr_get_interval").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_rr_get_interval(pid, tp.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_setaffinity) {
    mock_calls({"sched_setaffinity"});
    const auto pid = number<pid_t>(10);
    const auto cpusetsize = number<size_t>(2);
    Sample mask{12};
    mock().expectOneCall("sched_setaffinity")
        .withParameter("pid", expected(pid))
        .withParameter("cpusetsize", expected(cpusetsize))
        .withParameter("mask", mask.before(), cpusetsize)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_setaffinity(pid, cpusetsize, mask.as<const cpu_set_t *>()));
    mock().expectOneCall("sched_setaffinity").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_setaffinity(pid, cpusetsize, mask.as<const cpu_set_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 41)
TEST(EveryFunction, sched_setattr) {
    mock_calls({"sched_setattr"});
    const auto pid = number<pid_t>(10);
    Sample attr{11};
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("sched_setattr")
        .withParameter("pid", expected(pid))
        .withParameter("attr", attr.before(), attr.sized(24))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_setattr(pid, attr.as<struct sched_attr *>(), flags));
    mock().expectOneCall("sched_setattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_setattr(pid, attr.as<struct sched_attr *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, sched_setparam) {
    mock_calls({"sched_setparam"});
    const auto pid = number<pid_t>(10);
    Sample param{11};
    mock().expectOneCall("sched_setparam")
        .withParameter("pid", expected(pid))
        .withParameter("param", param.before(), sizeof(std::remove_pointer_t<const struct sched_param *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_setparam(pid, param.as<const struct sched_param *>()));
    mock().expectOneCall("sched_setparam").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_setparam(pid, param.as<const struct sched_param *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_setscheduler) {
    mock_calls({"sched_setscheduler"});
    const auto pid = number<pid_t>(10);
    const auto policy = number<int>(11);
    Sample param{12};
    mock().expectOneCall("sched_setscheduler")
        .withParameter("pid", expected(pid))
        .withParameter("policy", expected(policy))
        .withParameter("param", param.before(), sizeof(std::remove_pointer_t<const struct sched_param *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_setscheduler(pid, policy, param.as<const struct sched_param *>()));
    mock().expectOneCall("sched_setscheduler").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_setscheduler(pid, policy, param.as<const struct sched_param *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sched_yield) {
    mock_calls({"sched_yield"});
    mock().expectOneCall("sched_yield")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sched_yield());
    mock().expectOneCall("sched_yield").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sched_yield());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, select) {
    mock_calls({"select"});
    const auto nfds = number<int>(10);
    Sample readfds{11};
    Sample writefds{12};
    Sample exceptfds{13};
    Sample timeout{14};
    mock().expectOneCall("select")
        .withParameter("nfds", expected(nfds))
        .withParameter("readfds", readfds.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("readfds", readfds.after(), Sample::size)
        .withParameter("writefds", writefds.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("writefds", writefds.after(), Sample::size)
        .withParameter("exceptfds", exceptfds.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("exceptfds", exceptfds.after(), Sample::size)
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<struct timeval *>))
        .withOutputParameterReturning("timeout", timeout.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::select(nfds, readfds.as<fd_set *>(), writefds.as<fd_set *>(), exceptfds.as<fd_set *>(), timeout.as<struct timeval *>()));
    readfds.check_written();
    writefds.check_written();
    exceptfds.check_written();
    timeout.check_written();
    mock().expectOneCall("select").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::select(nfds, readfds.as<fd_set *>(), writefds.as<fd_set *>(), exceptfds.as<fd_set *>(), timeout.as<struct timeval *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, semget) {
    mock_calls({"semget"});
    const auto key = number<key_t>(10);
    const auto nsems = number<int>(11);
    const auto semflg = number<int>(12);
    mock().expectOneCall("semget")
        .withParameter("key", expected(key))
        .withParameter("nsems", expected(nsems))
        .withParameter("semflg", expected(semflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::semget(key, nsems, semflg));
    mock().expectOneCall("semget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::semget(key, nsems, semflg));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, semop) {
    mock_calls({"semop"});
    const auto semid = number<int>(10);
    Sample sops{11};
    const auto nsops = number<size_t>(2);
    mock().expectOneCall("semop")
        .withParameter("semid", expected(semid))
        .withParameter("sops", sops.before(), static_cast<std::size_t>(nsops) * sizeof(std::remove_pointer_t<struct sembuf *>))
        .withParameter("nsops", expected(nsops))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::semop(semid, sops.as<struct sembuf *>(), nsops));
    mock().expectOneCall("semop").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::semop(semid, sops.as<struct sembuf *>(), nsops));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, semtimedop) {
    mock_calls({"semtimedop"});
    const auto semid = number<int>(10);
    Sample sops{11};
    const auto nsops = number<size_t>(2);
    Sample timeout{13};
    mock().expectOneCall("semtimedop")
        .withParameter("semid", expected(semid))
        .withParameter("sops", sops.before(), static_cast<std::size_t>(nsops) * sizeof(std::remove_pointer_t<struct sembuf *>))
        .withParameter("nsops", expected(nsops))
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::semtimedop(semid, sops.as<struct sembuf *>(), nsops, timeout.as<const struct timespec *>()));
    mock().expectOneCall("semtimedop").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::semtimedop(semid, sops.as<struct sembuf *>(), nsops, timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, send) {
    mock_calls({"send"});
    const auto sockfd = number<int>(10);
    Sample buf{11};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(13);
    mock().expectOneCall("send")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("buf", buf.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::send(sockfd, buf.as<const void *>(), size, flags));
    mock().expectOneCall("send").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::send(sockfd, buf.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sendfile) {
    mock_calls({"sendfile"});
    const auto out_fd = number<int>(10);
    const auto in_fd = number<int>(11);
    Sample offset{12};
    const auto count = number<size_t>(13);
    mock().expectOneCall("sendfile")
        .withParameter("out_fd", expected(out_fd))
        .withParameter("in_fd", expected(in_fd))
        .withParameter("offset", offset.before(), sizeof(std::remove_pointer_t<off_t *>))
        .withOutputParameterReturning("offset", offset.after(), Sample::size)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sendfile(out_fd, in_fd, offset.as<off_t *>(), count));
    offset.check_written();
    mock().expectOneCall("sendfile").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sendfile(out_fd, in_fd, offset.as<off_t *>(), count));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sendmmsg) {
    mock_calls({"sendmmsg"});
    const auto sockfd = number<int>(10);
    Sample msgvec{11};
    const auto n = number<unsigned int>(2);
    const auto flags = number<int>(13);
    mock().expectOneCall("sendmmsg")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("msgvec", msgvec.before(), static_cast<std::size_t>(n) * sizeof(std::remove_pointer_t<struct mmsghdr *>))
        .withOutputParameterReturning("msgvec", msgvec.after(), Sample::size)
        .withParameter("n", expected(n))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sendmmsg(sockfd, msgvec.as<struct mmsghdr *>(), n, flags));
    msgvec.check_written();
    mock().expectOneCall("sendmmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sendmmsg(sockfd, msgvec.as<struct mmsghdr *>(), n, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sendmsg) {
    mock_calls({"sendmsg"});
    const auto sockfd = number<int>(10);
    Sample msg{11};
    const auto flags = number<int>(12);
    mock().expectOneCall("sendmsg")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("msg", msg.before(), sizeof(std::remove_pointer_t<const struct msghdr *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sendmsg(sockfd, msg.as<const struct msghdr *>(), flags));
    mock().expectOneCall("sendmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sendmsg(sockfd, msg.as<const struct msghdr *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sendto) {
    mock_calls({"sendto"});
    const auto sockfd = number<int>(10);
    Sample buf{11};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(13);
    Sample dest_addr{14};
    const auto addrlen = number<socklen_t>(2);
    mock().expectOneCall("sendto")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("buf", buf.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .withParameter("dest_addr", dest_addr.before(), addrlen)
        .withParameter("addrlen", expected(addrlen))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sendto(sockfd, buf.as<const void *>(), size, flags, dest_addr.as<const struct sockaddr *>(), addrlen));
    mock().expectOneCall("sendto").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sendto(sockfd, buf.as<const void *>(), size, flags, dest_addr.as<const struct sockaddr *>(), addrlen));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setdomainname) {
    mock_calls({"setdomainname"});
    Sample name{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("setdomainname")
        .withParameter("name", name.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setdomainname(name.as<const char *>(), size));
    mock().expectOneCall("setdomainname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setdomainname(name.as<const char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setegid) {
    mock_calls({"setegid"});
    const auto egid = number<gid_t>(10);
    mock().expectOneCall("setegid")
        .withParameter("egid", expected(egid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setegid(egid));
    mock().expectOneCall("setegid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setegid(egid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, seteuid) {
    mock_calls({"seteuid"});
    const auto euid = number<uid_t>(10);
    mock().expectOneCall("seteuid")
        .withParameter("euid", expected(euid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::seteuid(euid));
    mock().expectOneCall("seteuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::seteuid(euid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setfsgid) {
    mock_calls({"setfsgid"});
    const auto fsgid = number<gid_t>(10);
    mock().expectOneCall("setfsgid")
        .withParameter("fsgid", expected(fsgid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setfsgid(fsgid));
    mock().expectOneCall("setfsgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setfsgid(fsgid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setfsuid) {
    mock_calls({"setfsuid"});
    const auto fsuid = number<uid_t>(10);
    mock().expectOneCall("setfsuid")
        .withParameter("fsuid", expected(fsuid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setfsuid(fsuid));
    mock().expectOneCall("setfsuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setfsuid(fsuid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setgid) {
    mock_calls({"setgid"});
    const auto gid = number<gid_t>(10);
    mock().expectOneCall("setgid")
        .withParameter("gid", expected(gid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setgid(gid));
    mock().expectOneCall("setgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setgid(gid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setgroups) {
    mock_calls({"setgroups"});
    const auto size = number<size_t>(2);
    Sample list{11};
    mock().expectOneCall("setgroups")
        .withParameter("size", expected(size))
        .withParameter("list", list.before(), static_cast<std::size_t>(size) * sizeof(std::remove_pointer_t<const gid_t *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setgroups(size, list.as<const gid_t *>()));
    mock().expectOneCall("setgroups").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setgroups(size, list.as<const gid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sethostname) {
    mock_calls({"sethostname"});
    Sample name{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("sethostname")
        .withParameter("name", name.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sethostname(name.as<const char *>(), size));
    mock().expectOneCall("sethostname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sethostname(name.as<const char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setitimer) {
    mock_calls({"setitimer"});
    const auto which = number<__itimer_which_t>(10);
    Sample new_value{11};
    Sample old_value{12};
    mock().expectOneCall("setitimer")
        .withParameter("which", expected(which))
        .withParameter("new_value", new_value.before(), sizeof(std::remove_pointer_t<const struct itimerval *>))
        .withOutputParameterReturning("old_value", old_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setitimer(which, new_value.as<const struct itimerval *>(), old_value.as<struct itimerval *>()));
    old_value.check_written();
    mock().expectOneCall("setitimer").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setitimer(which, new_value.as<const struct itimerval *>(), old_value.as<struct itimerval *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setns) {
    mock_calls({"setns"});
    const auto fd = number<int>(10);
    const auto nstype = number<int>(11);
    mock().expectOneCall("setns")
        .withParameter("fd", expected(fd))
        .withParameter("nstype", expected(nstype))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setns(fd, nstype));
    mock().expectOneCall("setns").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setns(fd, nstype));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setpgid) {
    mock_calls({"setpgid"});
    const auto pid = number<pid_t>(10);
    const auto pgid = number<pid_t>(11);
    mock().expectOneCall("setpgid")
        .withParameter("pid", expected(pid))
        .withParameter("pgid", expected(pgid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setpgid(pid, pgid));
    mock().expectOneCall("setpgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setpgid(pid, pgid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setpgrp) {
    mock_calls({"setpgrp"});
    mock().expectOneCall("setpgrp")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setpgrp());
    mock().expectOneCall("setpgrp").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setpgrp());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setpriority) {
    mock_calls({"setpriority"});
    const auto which = number<__priority_which_t>(10);
    const auto who = number<id_t>(11);
    const auto prio = number<int>(12);
    mock().expectOneCall("setpriority")
        .withParameter("which", expected(which))
        .withParameter("who", expected(who))
        .withParameter("prio", expected(prio))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setpriority(which, who, prio));
    mock().expectOneCall("setpriority").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setpriority(which, who, prio));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setregid) {
    mock_calls({"setregid"});
    const auto rgid = number<gid_t>(10);
    const auto egid = number<gid_t>(11);
    mock().expectOneCall("setregid")
        .withParameter("rgid", expected(rgid))
        .withParameter("egid", expected(egid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setregid(rgid, egid));
    mock().expectOneCall("setregid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setregid(rgid, egid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setresgid) {
    mock_calls({"setresgid"});
    const auto rgid = number<gid_t>(10);
    const auto egid = number<gid_t>(11);
    const auto sgid = number<gid_t>(12);
    mock().expectOneCall("setresgid")
        .withParameter("rgid", expected(rgid))
        .withParameter("egid", expected(egid))
        .withParameter("sgid", expected(sgid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setresgid(rgid, egid, sgid));
    mock().expectOneCall("setresgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setresgid(rgid, egid, sgid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setresuid) {
    mock_calls({"setresuid"});
    const auto ruid = number<uid_t>(10);
    const auto euid = number<uid_t>(11);
    const auto suid = number<uid_t>(12);
    mock().expectOneCall("setresuid")
        .withParameter("ruid", expected(ruid))
        .withParameter("euid", expected(euid))
        .withParameter("suid", expected(suid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setresuid(ruid, euid, suid));
    mock().expectOneCall("setresuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setresuid(ruid, euid, suid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setreuid) {
    mock_calls({"setreuid"});
    const auto ruid = number<uid_t>(10);
    const auto euid = number<uid_t>(11);
    mock().expectOneCall("setreuid")
        .withParameter("ruid", expected(ruid))
        .withParameter("euid", expected(euid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setreuid(ruid, euid));
    mock().expectOneCall("setreuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setreuid(ruid, euid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setrlimit) {
    mock_calls({"setrlimit"});
    const auto resource = number<__rlimit_resource_t>(10);
    Sample rlim{11};
    mock().expectOneCall("setrlimit")
        .withParameter("resource", expected(resource))
        .withParameter("rlim", rlim.before(), sizeof(std::remove_pointer_t<const struct rlimit *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setrlimit(resource, rlim.as<const struct rlimit *>()));
    mock().expectOneCall("setrlimit").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setrlimit(resource, rlim.as<const struct rlimit *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setsid) {
    mock_calls({"setsid"});
    mock().expectOneCall("setsid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setsid());
    mock().expectOneCall("setsid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setsid());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setsockopt) {
    mock_calls({"setsockopt"});
    const auto sockfd = number<int>(10);
    const auto level = number<int>(11);
    const auto optname = number<int>(12);
    Sample optval{13};
    const auto optlen = number<socklen_t>(2);
    mock().expectOneCall("setsockopt")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("level", expected(level))
        .withParameter("optname", expected(optname))
        .withParameter("optval", optval.before(), optlen)
        .withParameter("optlen", expected(optlen))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setsockopt(sockfd, level, optname, optval.as<const void *>(), optlen));
    mock().expectOneCall("setsockopt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setsockopt(sockfd, level, optname, optval.as<const void *>(), optlen));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, settimeofday) {
    mock_calls({"settimeofday"});
    Sample tv{10};
    Sample tz{11};
    mock().expectOneCall("settimeofday")
        .withParameter("tv", tv.before(), sizeof(std::remove_pointer_t<const struct timeval *>))
        .withParameter("tz", tz.before(), sizeof(std::remove_pointer_t<const struct timezone *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::settimeofday(tv.as<const struct timeval *>(), tz.as<const struct timezone *>()));
    mock().expectOneCall("settimeofday").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::settimeofday(tv.as<const struct timeval *>(), tz.as<const struct timezone *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setuid) {
    mock_calls({"setuid"});
    const auto uid = number<uid_t>(10);
    mock().expectOneCall("setuid")
        .withParameter("uid", expected(uid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setuid(uid));
    mock().expectOneCall("setuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setuid(uid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, setxattr) {
    mock_calls({"setxattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    Sample value{12};
    const auto size = number<size_t>(2);
    const auto flags = number<int>(14);
    mock().expectOneCall("setxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withParameter("value", value.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::setxattr(path, name, value.as<const void *>(), size, flags));
    mock().expectOneCall("setxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::setxattr(path, name, value.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, shmat) {
    mock_calls({"shmat"});
    const auto shmid = number<int>(10);
    Sample shmaddr{11};
    const auto shmflg = number<int>(12);
    mock().expectOneCall("shmat")
        .withParameter("shmid", expected(shmid))
        .withParameter("shmaddr", static_cast<const void*>(shmaddr.place()))
        .withParameter("shmflg", expected(shmflg))
        .andReturnValue(somewhere());
    POINTERS_EQUAL(somewhere(), reinterpret_cast<void*>(::shmat(shmid, shmaddr.as<const void *>(), shmflg)));
    mock().expectOneCall("shmat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    POINTERS_EQUAL(reinterpret_cast<void*>(-1), reinterpret_cast<void*>(::shmat(shmid, shmaddr.as<const void *>(), shmflg)));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, shmctl) {
    mock_calls({"shmctl"});
    const auto shmid = number<int>(10);
    const auto op = number<int>(11);
    Sample buf{12};
    mock().expectOneCall("shmctl")
        .withParameter("shmid", expected(shmid))
        .withParameter("op", expected(op))
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct shmid_ds *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::shmctl(shmid, op, buf.as<struct shmid_ds *>()));
    buf.check_written();
    mock().expectOneCall("shmctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::shmctl(shmid, op, buf.as<struct shmid_ds *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, shmdt) {
    mock_calls({"shmdt"});
    Sample shmaddr{10};
    mock().expectOneCall("shmdt")
        .withParameter("shmaddr", static_cast<const void*>(shmaddr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::shmdt(shmaddr.as<const void *>()));
    mock().expectOneCall("shmdt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::shmdt(shmaddr.as<const void *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, shmget) {
    mock_calls({"shmget"});
    const auto key = number<key_t>(10);
    const auto size = number<size_t>(11);
    const auto shmflg = number<int>(12);
    mock().expectOneCall("shmget")
        .withParameter("key", expected(key))
        .withParameter("size", expected(size))
        .withParameter("shmflg", expected(shmflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::shmget(key, size, shmflg));
    mock().expectOneCall("shmget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::shmget(key, size, shmflg));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, shutdown) {
    mock_calls({"shutdown"});
    const auto sockfd = number<int>(10);
    const auto how = number<int>(11);
    mock().expectOneCall("shutdown")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("how", expected(how))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::shutdown(sockfd, how));
    mock().expectOneCall("shutdown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::shutdown(sockfd, how));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigaction) {
    mock_calls({"sigaction"});
    const auto signum = number<int>(10);
    Sample act{11};
    Sample oldact{12};
    mock().expectOneCall("sigaction")
        .withParameter("signum", expected(signum))
        .withParameter("act", act.before(), sizeof(std::remove_pointer_t<const struct sigaction *>))
        .withOutputParameterReturning("oldact", oldact.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigaction(signum, act.as<const struct sigaction *>(), oldact.as<struct sigaction *>()));
    oldact.check_written();
    mock().expectOneCall("sigaction").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigaction(signum, act.as<const struct sigaction *>(), oldact.as<struct sigaction *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigaltstack) {
    mock_calls({"sigaltstack"});
    Sample ss{10};
    Sample old_ss{11};
    mock().expectOneCall("sigaltstack")
        .withParameter("ss", ss.before(), sizeof(std::remove_pointer_t<const stack_t *>))
        .withOutputParameterReturning("old_ss", old_ss.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigaltstack(ss.as<const stack_t *>(), old_ss.as<stack_t *>()));
    old_ss.check_written();
    mock().expectOneCall("sigaltstack").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigaltstack(ss.as<const stack_t *>(), old_ss.as<stack_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, signal) {
    mock_calls({"signal"});
    const auto signum = number<int>(10);
    const auto handler = reinterpret_cast<sighandler_t>(nothing);
    mock().expectOneCall("signal")
        .withParameter("signum", expected(signum))
        .withParameter("handler", nothing)
        .andReturnValue(somewhere());
    POINTERS_EQUAL(somewhere(), reinterpret_cast<void*>(::signal(signum, handler)));
    mock().expectOneCall("signal").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    POINTERS_EQUAL(reinterpret_cast<void*>(-1), reinterpret_cast<void*>(::signal(signum, handler)));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, signalfd) {
    mock_calls({"signalfd"});
    const auto fd = number<int>(10);
    Sample mask{11};
    const auto flags = number<int>(12);
    mock().expectOneCall("signalfd")
        .withParameter("fd", expected(fd))
        .withParameter("mask", mask.before(), _NSIG / 8)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::signalfd(fd, mask.as<const sigset_t *>(), flags));
    mock().expectOneCall("signalfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::signalfd(fd, mask.as<const sigset_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigpending) {
    mock_calls({"sigpending"});
    Sample set{10};
    mock().expectOneCall("sigpending")
        .withOutputParameterReturning("set", set.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigpending(set.as<sigset_t *>()));
    set.check_written();
    mock().expectOneCall("sigpending").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigpending(set.as<sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigprocmask) {
    mock_calls({"sigprocmask"});
    const auto how = number<int>(10);
    Sample set{11};
    Sample oldset{12};
    mock().expectOneCall("sigprocmask")
        .withParameter("how", expected(how))
        .withParameter("set", set.before(), _NSIG / 8)
        .withOutputParameterReturning("oldset", oldset.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigprocmask(how, set.as<const sigset_t *>(), oldset.as<sigset_t *>()));
    oldset.check_written();
    mock().expectOneCall("sigprocmask").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigprocmask(how, set.as<const sigset_t *>(), oldset.as<sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigsuspend) {
    mock_calls({"sigsuspend"});
    Sample mask{10};
    mock().expectOneCall("sigsuspend")
        .withParameter("mask", mask.before(), _NSIG / 8)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigsuspend(mask.as<const sigset_t *>()));
    mock().expectOneCall("sigsuspend").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigsuspend(mask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigtimedwait) {
    mock_calls({"sigtimedwait"});
    Sample set{10};
    Sample info{11};
    Sample timeout{12};
    mock().expectOneCall("sigtimedwait")
        .withParameter("set", set.before(), _NSIG / 8)
        .withOutputParameterReturning("info", info.after(), Sample::size)
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigtimedwait(set.as<const sigset_t *>(), info.as<siginfo_t *>(), timeout.as<const struct timespec *>()));
    info.check_written();
    mock().expectOneCall("sigtimedwait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigtimedwait(set.as<const sigset_t *>(), info.as<siginfo_t *>(), timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sigwaitinfo) {
    mock_calls({"sigwaitinfo"});
    Sample set{10};
    Sample info{11};
    mock().expectOneCall("sigwaitinfo")
        .withParameter("set", set.before(), _NSIG / 8)
        .withOutputParameterReturning("info", info.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sigwaitinfo(set.as<const sigset_t *>(), info.as<siginfo_t *>()));
    info.check_written();
    mock().expectOneCall("sigwaitinfo").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sigwaitinfo(set.as<const sigset_t *>(), info.as<siginfo_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, socket) {
    mock_calls({"socket"});
    const auto domain = number<int>(10);
    const auto type = number<int>(11);
    const auto protocol = number<int>(12);
    mock().expectOneCall("socket")
        .withParameter("domain", expected(domain))
        .withParameter("type", expected(type))
        .withParameter("protocol", expected(protocol))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::socket(domain, type, protocol));
    mock().expectOneCall("socket").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::socket(domain, type, protocol));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, socketpair) {
    mock_calls({"socketpair"});
    const auto domain = number<int>(10);
    const auto type = number<int>(11);
    const auto protocol = number<int>(12);
    Sample sv{13};
    mock().expectOneCall("socketpair")
        .withParameter("domain", expected(domain))
        .withParameter("type", expected(type))
        .withParameter("protocol", expected(protocol))
        .withOutputParameterReturning("sv", sv.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::socketpair(domain, type, protocol, sv.as<int *>()));
    sv.check_written();
    mock().expectOneCall("socketpair").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::socketpair(domain, type, protocol, sv.as<int *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, splice) {
    mock_calls({"splice"});
    const auto fd_in = number<int>(10);
    Sample off_in{11};
    const auto fd_out = number<int>(12);
    Sample off_out{13};
    const auto size = number<size_t>(14);
    const auto flags = number<unsigned int>(15);
    mock().expectOneCall("splice")
        .withParameter("fd_in", expected(fd_in))
        .withParameter("off_in", off_in.before(), sizeof(std::remove_pointer_t<off_t *>))
        .withOutputParameterReturning("off_in", off_in.after(), Sample::size)
        .withParameter("fd_out", expected(fd_out))
        .withParameter("off_out", off_out.before(), sizeof(std::remove_pointer_t<off_t *>))
        .withOutputParameterReturning("off_out", off_out.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::splice(fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    off_in.check_written();
    off_out.check_written();
    mock().expectOneCall("splice").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::splice(fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 33)
TEST(EveryFunction, stat) {
    mock_calls({"stat"});
    const char* const path = "the path";
    Sample statbuf{11};
    mock().expectOneCall("stat")
        .withParameter("path", path)
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::stat(path, statbuf.as<struct stat *>()));
    statbuf.check_written();
    mock().expectOneCall("stat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::stat(path, statbuf.as<struct stat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, statfs) {
    mock_calls({"statfs"});
    const char* const path = "the path";
    Sample buf{11};
    mock().expectOneCall("statfs")
        .withParameter("path", path)
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::statfs(path, buf.as<struct statfs *>()));
    buf.check_written();
    mock().expectOneCall("statfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::statfs(path, buf.as<struct statfs *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, statx) {
    mock_calls({"statx"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<int>(12);
    const auto mask = number<unsigned int>(13);
    Sample statxbuf{14};
    mock().expectOneCall("statx")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .withParameter("mask", expected(mask))
        .withOutputParameterReturning("statxbuf", statxbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::statx(dirfd, path, flags, mask, statxbuf.as<struct statx *>()));
    statxbuf.check_written();
    mock().expectOneCall("statx").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::statx(dirfd, path, flags, mask, statxbuf.as<struct statx *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, swapoff) {
    mock_calls({"swapoff"});
    const char* const path = "the path";
    mock().expectOneCall("swapoff")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::swapoff(path));
    mock().expectOneCall("swapoff").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::swapoff(path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, swapon) {
    mock_calls({"swapon"});
    const char* const path = "the path";
    const auto swapflags = number<int>(11);
    mock().expectOneCall("swapon")
        .withParameter("path", path)
        .withParameter("swapflags", expected(swapflags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::swapon(path, swapflags));
    mock().expectOneCall("swapon").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::swapon(path, swapflags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, symlink) {
    mock_calls({"symlink"});
    const char* const target = "the target";
    const char* const linkpath = "the linkpath";
    mock().expectOneCall("symlink")
        .withParameter("target", target)
        .withParameter("linkpath", linkpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::symlink(target, linkpath));
    mock().expectOneCall("symlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::symlink(target, linkpath));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, symlinkat) {
    mock_calls({"symlinkat"});
    const char* const target = "the target";
    const auto newdirfd = number<int>(11);
    const char* const linkpath = "the linkpath";
    mock().expectOneCall("symlinkat")
        .withParameter("target", target)
        .withParameter("newdirfd", expected(newdirfd))
        .withParameter("linkpath", linkpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::symlinkat(target, newdirfd, linkpath));
    mock().expectOneCall("symlinkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::symlinkat(target, newdirfd, linkpath));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sync) {
    mock_calls({"sync"});
    mock().expectOneCall("sync");
    ::sync();
}

TEST(EveryFunction, sync_file_range) {
    mock_calls({"sync_file_range"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto nbytes = number<off_t>(12);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("sync_file_range")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("nbytes", expected(nbytes))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sync_file_range(fd, offset, nbytes, flags));
    mock().expectOneCall("sync_file_range").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sync_file_range(fd, offset, nbytes, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, syncfs) {
    mock_calls({"syncfs"});
    const auto fd = number<int>(10);
    mock().expectOneCall("syncfs")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syncfs(fd));
    mock().expectOneCall("syncfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syncfs(fd));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, sysinfo) {
    mock_calls({"sysinfo"});
    Sample info{10};
    mock().expectOneCall("sysinfo")
        .withOutputParameterReturning("info", info.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::sysinfo(info.as<struct sysinfo *>()));
    info.check_written();
    mock().expectOneCall("sysinfo").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::sysinfo(info.as<struct sysinfo *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, tee) {
    mock_calls({"tee"});
    const auto fd_in = number<int>(10);
    const auto fd_out = number<int>(11);
    const auto size = number<size_t>(12);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("tee")
        .withParameter("fd_in", expected(fd_in))
        .withParameter("fd_out", expected(fd_out))
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::tee(fd_in, fd_out, size, flags));
    mock().expectOneCall("tee").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::tee(fd_in, fd_out, size, flags));
    LONGS_EQUAL(EPERM, errno);
}

#if __GLIBC_PREREQ(2, 30)
TEST(EveryFunction, tgkill) {
    mock_calls({"tgkill"});
    const auto tgid = number<pid_t>(10);
    const auto tid = number<pid_t>(11);
    const auto sig = number<int>(12);
    mock().expectOneCall("tgkill")
        .withParameter("tgid", expected(tgid))
        .withParameter("tid", expected(tid))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::tgkill(tgid, tid, sig));
    mock().expectOneCall("tgkill").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::tgkill(tgid, tid, sig));
    LONGS_EQUAL(EPERM, errno);
}
#endif

TEST(EveryFunction, time) {
    mock_calls({"time"});
    Sample tloc{10};
    mock().expectOneCall("time")
        .withOutputParameterReturning("tloc", tloc.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::time(tloc.as<time_t *>()));
    tloc.check_written();
    mock().expectOneCall("time").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::time(tloc.as<time_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timer_create) {
    mock_calls({"timer_create"});
    const auto clockid = number<clockid_t>(10);
    Sample sevp{11};
    Sample timerid{12};
    mock().expectOneCall("timer_create")
        .withParameter("clockid", expected(clockid))
        .withParameter("sevp", sevp.before(), sizeof(std::remove_pointer_t<struct sigevent *>))
        .withOutputParameterReturning("timerid", timerid.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timer_create(clockid, sevp.as<struct sigevent *>(), timerid.as<timer_t *>()));
    timerid.check_written();
    mock().expectOneCall("timer_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timer_create(clockid, sevp.as<struct sigevent *>(), timerid.as<timer_t *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timer_delete) {
    mock_calls({"timer_delete"});
    const auto timerid = number<timer_t>(10);
    mock().expectOneCall("timer_delete")
        .withParameter("timerid", expected(timerid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timer_delete(timerid));
    mock().expectOneCall("timer_delete").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timer_delete(timerid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timer_getoverrun) {
    mock_calls({"timer_getoverrun"});
    const auto timerid = number<timer_t>(10);
    mock().expectOneCall("timer_getoverrun")
        .withParameter("timerid", expected(timerid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timer_getoverrun(timerid));
    mock().expectOneCall("timer_getoverrun").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timer_getoverrun(timerid));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timer_gettime) {
    mock_calls({"timer_gettime"});
    const auto timerid = number<timer_t>(10);
    Sample curr_value{11};
    mock().expectOneCall("timer_gettime")
        .withParameter("timerid", expected(timerid))
        .withOutputParameterReturning("curr_value", curr_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timer_gettime(timerid, curr_value.as<struct itimerspec *>()));
    curr_value.check_written();
    mock().expectOneCall("timer_gettime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timer_gettime(timerid, curr_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timer_settime) {
    mock_calls({"timer_settime"});
    const auto timerid = number<timer_t>(10);
    const auto flags = number<int>(11);
    Sample new_value{12};
    Sample old_value{13};
    mock().expectOneCall("timer_settime")
        .withParameter("timerid", expected(timerid))
        .withParameter("flags", expected(flags))
        .withParameter("new_value", new_value.before(), sizeof(std::remove_pointer_t<const struct itimerspec *>))
        .withOutputParameterReturning("old_value", old_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timer_settime(timerid, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    old_value.check_written();
    mock().expectOneCall("timer_settime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timer_settime(timerid, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timerfd_create) {
    mock_calls({"timerfd_create"});
    const auto clockid = number<int>(10);
    const auto flags = number<int>(11);
    mock().expectOneCall("timerfd_create")
        .withParameter("clockid", expected(clockid))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timerfd_create(clockid, flags));
    mock().expectOneCall("timerfd_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timerfd_create(clockid, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timerfd_gettime) {
    mock_calls({"timerfd_gettime"});
    const auto fd = number<int>(10);
    Sample curr_value{11};
    mock().expectOneCall("timerfd_gettime")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("curr_value", curr_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timerfd_gettime(fd, curr_value.as<struct itimerspec *>()));
    curr_value.check_written();
    mock().expectOneCall("timerfd_gettime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timerfd_gettime(fd, curr_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, timerfd_settime) {
    mock_calls({"timerfd_settime"});
    const auto fd = number<int>(10);
    const auto flags = number<int>(11);
    Sample new_value{12};
    Sample old_value{13};
    mock().expectOneCall("timerfd_settime")
        .withParameter("fd", expected(fd))
        .withParameter("flags", expected(flags))
        .withParameter("new_value", new_value.before(), sizeof(std::remove_pointer_t<const struct itimerspec *>))
        .withOutputParameterReturning("old_value", old_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::timerfd_settime(fd, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    old_value.check_written();
    mock().expectOneCall("timerfd_settime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::timerfd_settime(fd, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, times) {
    mock_calls({"times"});
    Sample buf{10};
    mock().expectOneCall("times")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::times(buf.as<struct tms *>()));
    buf.check_written();
    mock().expectOneCall("times").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::times(buf.as<struct tms *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, truncate) {
    mock_calls({"truncate"});
    const char* const path = "the path";
    const auto length = number<off_t>(11);
    mock().expectOneCall("truncate")
        .withParameter("path", path)
        .withParameter("length", expected(length))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::truncate(path, length));
    mock().expectOneCall("truncate").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::truncate(path, length));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, umask) {
    mock_calls({"umask"});
    const auto mask = number<mode_t>(10);
    mock().expectOneCall("umask")
        .withParameter("mask", expected(mask))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::umask(mask));
}

TEST(EveryFunction, umount) {
    mock_calls({"umount"});
    const char* const target = "the target";
    mock().expectOneCall("umount")
        .withParameter("target", target)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::umount(target));
    mock().expectOneCall("umount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::umount(target));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, umount2) {
    mock_calls({"umount2"});
    const char* const target = "the target";
    const auto flags = number<int>(11);
    mock().expectOneCall("umount2")
        .withParameter("target", target)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::umount2(target, flags));
    mock().expectOneCall("umount2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::umount2(target, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, uname) {
    mock_calls({"uname"});
    Sample buf{10};
    mock().expectOneCall("uname")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::uname(buf.as<struct utsname *>()));
    buf.check_written();
    mock().expectOneCall("uname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::uname(buf.as<struct utsname *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, unlink) {
    mock_calls({"unlink"});
    const char* const path = "the path";
    mock().expectOneCall("unlink")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::unlink(path));
    mock().expectOneCall("unlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::unlink(path));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, unlinkat) {
    mock_calls({"unlinkat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<int>(12);
    mock().expectOneCall("unlinkat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::unlinkat(dirfd, path, flags));
    mock().expectOneCall("unlinkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::unlinkat(dirfd, path, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, unshare) {
    mock_calls({"unshare"});
    const auto flags = number<int>(10);
    mock().expectOneCall("unshare")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::unshare(flags));
    mock().expectOneCall("unshare").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::unshare(flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, utime) {
    mock_calls({"utime"});
    const char* const path = "the path";
    Sample times{11};
    mock().expectOneCall("utime")
        .withParameter("path", path)
        .withParameter("times", times.before(), sizeof(std::remove_pointer_t<const struct utimbuf *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::utime(path, times.as<const struct utimbuf *>()));
    mock().expectOneCall("utime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::utime(path, times.as<const struct utimbuf *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, utimensat) {
    mock_calls({"utimensat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample times{12};
    const auto flags = number<int>(13);
    mock().expectOneCall("utimensat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("times", times.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct timespec *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::utimensat(dirfd, path, times.as<const struct timespec *>(), flags));
    mock().expectOneCall("utimensat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::utimensat(dirfd, path, times.as<const struct timespec *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, utimes) {
    mock_calls({"utimes"});
    const char* const path = "the path";
    Sample times{11};
    mock().expectOneCall("utimes")
        .withParameter("path", path)
        .withParameter("times", times.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct timeval *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::utimes(path, times.as<const struct timeval *>()));
    mock().expectOneCall("utimes").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::utimes(path, times.as<const struct timeval *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, vhangup) {
    mock_calls({"vhangup"});
    mock().expectOneCall("vhangup")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::vhangup());
    mock().expectOneCall("vhangup").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::vhangup());
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, vmsplice) {
    mock_calls({"vmsplice"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto nr_segs = number<size_t>(2);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("vmsplice")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(nr_segs) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("nr_segs", expected(nr_segs))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::vmsplice(fd, iov.as<const struct iovec *>(), nr_segs, flags));
    mock().expectOneCall("vmsplice").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::vmsplice(fd, iov.as<const struct iovec *>(), nr_segs, flags));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, wait) {
    mock_calls({"wait"});
    Sample wstatus{10};
    mock().expectOneCall("wait")
        .withOutputParameterReturning("wstatus", wstatus.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::wait(wstatus.as<int *>()));
    wstatus.check_written();
    mock().expectOneCall("wait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::wait(wstatus.as<int *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, wait3) {
    mock_calls({"wait3"});
    Sample wstatus{10};
    const auto options = number<int>(11);
    Sample rusage{12};
    mock().expectOneCall("wait3")
        .withOutputParameterReturning("wstatus", wstatus.after(), Sample::size)
        .withParameter("options", expected(options))
        .withOutputParameterReturning("rusage", rusage.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::wait3(wstatus.as<int *>(), options, rusage.as<struct rusage *>()));
    wstatus.check_written();
    rusage.check_written();
    mock().expectOneCall("wait3").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::wait3(wstatus.as<int *>(), options, rusage.as<struct rusage *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, wait4) {
    mock_calls({"wait4"});
    const auto pid = number<pid_t>(10);
    Sample wstatus{11};
    const auto options = number<int>(12);
    Sample rusage{13};
    mock().expectOneCall("wait4")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("wstatus", wstatus.after(), Sample::size)
        .withParameter("options", expected(options))
        .withOutputParameterReturning("rusage", rusage.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::wait4(pid, wstatus.as<int *>(), options, rusage.as<struct rusage *>()));
    wstatus.check_written();
    rusage.check_written();
    mock().expectOneCall("wait4").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::wait4(pid, wstatus.as<int *>(), options, rusage.as<struct rusage *>()));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, waitid) {
    mock_calls({"waitid"});
    const auto idtype = number<idtype_t>(10);
    const auto id = number<id_t>(11);
    Sample infop{12};
    const auto options = number<int>(13);
    mock().expectOneCall("waitid")
        .withParameter("idtype", expected(idtype))
        .withParameter("id", expected(id))
        .withOutputParameterReturning("infop", infop.after(), Sample::size)
        .withParameter("options", expected(options))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::waitid(idtype, id, infop.as<siginfo_t *>(), options));
    infop.check_written();
    mock().expectOneCall("waitid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::waitid(idtype, id, infop.as<siginfo_t *>(), options));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, waitpid) {
    mock_calls({"waitpid"});
    const auto pid = number<pid_t>(10);
    Sample wstatus{11};
    const auto options = number<int>(12);
    mock().expectOneCall("waitpid")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("wstatus", wstatus.after(), Sample::size)
        .withParameter("options", expected(options))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::waitpid(pid, wstatus.as<int *>(), options));
    wstatus.check_written();
    mock().expectOneCall("waitpid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::waitpid(pid, wstatus.as<int *>(), options));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, write) {
    mock_calls({"write"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    mock().expectOneCall("write")
        .withParameter("fd", expected(fd))
        .withParameter("buf", buf.before(), count)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::write(fd, buf.as<const void *>(), count));
    mock().expectOneCall("write").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::write(fd, buf.as<const void *>(), count));
    LONGS_EQUAL(EPERM, errno);
}

TEST(EveryFunction, writev) {
    mock_calls({"writev"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    mock().expectOneCall("writev")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::writev(fd, iov.as<const struct iovec *>(), iovcnt));
    mock().expectOneCall("writev").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::writev(fd, iov.as<const struct iovec *>(), iovcnt));
    LONGS_EQUAL(EPERM, errno);
}
