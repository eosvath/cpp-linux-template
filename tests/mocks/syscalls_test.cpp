// SPDX-License-Identifier: Apache-2.0
// Made by tools/make_syscall_mocks.py from mocks/syscalls.def. Change those, not this.
/** @file syscalls_test.cpp @brief Every number of syscall() once, with every parameter expected. */
#include "every_call.hpp"

TEST_GROUP_BASE(EverySyscall, WithMockedCalls) {};

#ifdef SYS_accept
TEST(EverySyscall, accept) {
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
    LONGS_EQUAL(7, ::syscall(SYS_accept, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("accept").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_accept, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_accept4
TEST(EverySyscall, accept4) {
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
    LONGS_EQUAL(7, ::syscall(SYS_accept4, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>(), flags));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("accept4").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_accept4, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_access
TEST(EverySyscall, access) {
    mock_calls({"access"});
    const char* const path = "the path";
    const auto mode = number<int>(11);
    mock().expectOneCall("access")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_access, path, mode));
    mock().expectOneCall("access").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_access, path, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_acct
TEST(EverySyscall, acct) {
    mock_calls({"acct"});
    const char* const path = "the path";
    mock().expectOneCall("acct")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_acct, path));
    mock().expectOneCall("acct").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_acct, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_add_key
TEST(EverySyscall, add_key) {
    mock_calls({"add_key"});
    const char* const type = "the type";
    const char* const description = "the description";
    Sample payload{12};
    const auto size = number<size_t>(2);
    const auto keyring = number<key_serial_t>(14);
    mock().expectOneCall("add_key")
        .withParameter("type", type)
        .withParameter("description", description)
        .withParameter("payload", payload.before(), size)
        .withParameter("size", expected(size))
        .withParameter("keyring", expected(keyring))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_add_key, type, description, payload.as<const void *>(), size, keyring));
    mock().expectOneCall("add_key").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_add_key, type, description, payload.as<const void *>(), size, keyring));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_adjtimex
TEST(EverySyscall, adjtimex) {
    mock_calls({"adjtimex"});
    Sample buf{10};
    mock().expectOneCall("adjtimex")
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct timex *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_adjtimex, buf.as<struct timex *>()));
    buf.check_written();
    mock().expectOneCall("adjtimex").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_adjtimex, buf.as<struct timex *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_alarm
TEST(EverySyscall, alarm) {
    mock_calls({"alarm"});
    const auto seconds = number<unsigned int>(10);
    mock().expectOneCall("alarm")
        .withParameter("seconds", expected(seconds))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_alarm, seconds));
    mock().expectOneCall("alarm").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_alarm, seconds));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_arch_prctl
TEST(EverySyscall, arch_prctl) {
    mock_calls({"arch_prctl"});
    const auto op = number<int>(10);
    Sample addr{11};
    mock().expectOneCall("arch_prctl")
        .withParameter("op", expected(op))
        .withParameter("addr", static_cast<void*>(addr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_arch_prctl, op, addr.as<unsigned long *>()));
    mock().expectOneCall("arch_prctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_arch_prctl, op, addr.as<unsigned long *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_bind
TEST(EverySyscall, bind) {
    mock_calls({"bind"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    const auto addrlen = number<socklen_t>(2);
    mock().expectOneCall("bind")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("addr", addr.before(), addrlen)
        .withParameter("addrlen", expected(addrlen))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_bind, sockfd, addr.as<const struct sockaddr *>(), addrlen));
    mock().expectOneCall("bind").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_bind, sockfd, addr.as<const struct sockaddr *>(), addrlen));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_bpf
TEST(EverySyscall, bpf) {
    mock_calls({"bpf"});
    const auto cmd = number<int>(10);
    Sample attr{11};
    const auto size = number<unsigned int>(2);
    mock().expectOneCall("bpf")
        .withParameter("cmd", expected(cmd))
        .withParameter("attr", attr.before(), size)
        .withOutputParameterReturning("attr", attr.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_bpf, cmd, attr.as<union bpf_attr *>(), size));
    attr.check_written();
    mock().expectOneCall("bpf").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_bpf, cmd, attr.as<union bpf_attr *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_brk
TEST(EverySyscall, brk) {
    mock_calls({"brk"});
    Sample addr{10};
    mock().expectOneCall("brk")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_brk, addr.as<void *>()));
    mock().expectOneCall("brk").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_brk, addr.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_cachestat
TEST(EverySyscall, cachestat) {
    mock_calls({"cachestat"});
    const auto fd = number<unsigned int>(10);
    Sample cstat_range{11};
    Sample cstat{12};
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("cachestat")
        .withParameter("fd", expected(fd))
        .withParameter("cstat_range", cstat_range.before(), 16)
        .withOutputParameterReturning("cstat", cstat.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_cachestat, fd, cstat_range.as<struct cachestat_range *>(), cstat.as<struct cachestat *>(), flags));
    cstat.check_written();
    mock().expectOneCall("cachestat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_cachestat, fd, cstat_range.as<struct cachestat_range *>(), cstat.as<struct cachestat *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_capget
TEST(EverySyscall, capget) {
    mock_calls({"capget"});
    Sample hdrp{10};
    Sample datap{11};
    mock().expectOneCall("capget")
        .withParameter("hdrp", hdrp.before(), sizeof(std::remove_pointer_t<cap_user_header_t>))
        .withOutputParameterReturning("hdrp", hdrp.after(), Sample::size)
        .withOutputParameterReturning("datap", datap.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_capget, hdrp.as<cap_user_header_t>(), datap.as<cap_user_data_t>()));
    hdrp.check_written();
    datap.check_written();
    mock().expectOneCall("capget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_capget, hdrp.as<cap_user_header_t>(), datap.as<cap_user_data_t>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_capset
TEST(EverySyscall, capset) {
    mock_calls({"capset"});
    Sample hdrp{10};
    Sample datap{11};
    mock().expectOneCall("capset")
        .withParameter("hdrp", hdrp.before(), sizeof(std::remove_pointer_t<cap_user_header_t>))
        .withParameter("datap", datap.before(), sizeof(std::remove_pointer_t<const cap_user_data_t>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_capset, hdrp.as<cap_user_header_t>(), datap.as<const cap_user_data_t>()));
    mock().expectOneCall("capset").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_capset, hdrp.as<cap_user_header_t>(), datap.as<const cap_user_data_t>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_chdir
TEST(EverySyscall, chdir) {
    mock_calls({"chdir"});
    const char* const path = "the path";
    mock().expectOneCall("chdir")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_chdir, path));
    mock().expectOneCall("chdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_chdir, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_chmod
TEST(EverySyscall, chmod) {
    mock_calls({"chmod"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("chmod")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_chmod, path, mode));
    mock().expectOneCall("chmod").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_chmod, path, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_chown
TEST(EverySyscall, chown) {
    mock_calls({"chown"});
    const char* const path = "the path";
    const auto owner = number<uid_t>(11);
    const auto group = number<gid_t>(12);
    mock().expectOneCall("chown")
        .withParameter("path", path)
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_chown, path, owner, group));
    mock().expectOneCall("chown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_chown, path, owner, group));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_chroot
TEST(EverySyscall, chroot) {
    mock_calls({"chroot"});
    const char* const path = "the path";
    mock().expectOneCall("chroot")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_chroot, path));
    mock().expectOneCall("chroot").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_chroot, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clock_adjtime
TEST(EverySyscall, clock_adjtime) {
    mock_calls({"clock_adjtime"});
    const auto clk_id = number<clockid_t>(10);
    Sample buf{11};
    mock().expectOneCall("clock_adjtime")
        .withParameter("clk_id", expected(clk_id))
        .withParameter("buf", buf.before(), sizeof(std::remove_pointer_t<struct timex *>))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_clock_adjtime, clk_id, buf.as<struct timex *>()));
    buf.check_written();
    mock().expectOneCall("clock_adjtime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clock_adjtime, clk_id, buf.as<struct timex *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clock_getres
TEST(EverySyscall, clock_getres) {
    mock_calls({"clock_getres"});
    const auto clockid = number<clockid_t>(10);
    Sample res{11};
    mock().expectOneCall("clock_getres")
        .withParameter("clockid", expected(clockid))
        .withOutputParameterReturning("res", res.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_clock_getres, clockid, res.as<struct timespec *>()));
    res.check_written();
    mock().expectOneCall("clock_getres").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clock_getres, clockid, res.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clock_gettime
TEST(EverySyscall, clock_gettime) {
    mock_calls({"clock_gettime"});
    const auto clockid = number<clockid_t>(10);
    Sample tp{11};
    mock().expectOneCall("clock_gettime")
        .withParameter("clockid", expected(clockid))
        .withOutputParameterReturning("tp", tp.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_clock_gettime, clockid, tp.as<struct timespec *>()));
    tp.check_written();
    mock().expectOneCall("clock_gettime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clock_gettime, clockid, tp.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clock_nanosleep
TEST(EverySyscall, clock_nanosleep) {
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
    LONGS_EQUAL(7, ::syscall(SYS_clock_nanosleep, clockid, flags, t.as<const struct timespec *>(), remain.as<struct timespec *>()));
    remain.check_written();
    mock().expectOneCall("clock_nanosleep").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clock_nanosleep, clockid, flags, t.as<const struct timespec *>(), remain.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clock_settime
TEST(EverySyscall, clock_settime) {
    mock_calls({"clock_settime"});
    const auto clockid = number<clockid_t>(10);
    Sample tp{11};
    mock().expectOneCall("clock_settime")
        .withParameter("clockid", expected(clockid))
        .withParameter("tp", tp.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_clock_settime, clockid, tp.as<const struct timespec *>()));
    mock().expectOneCall("clock_settime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clock_settime, clockid, tp.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clone
TEST(EverySyscall, clone) {
    mock_calls({"clone"});
    const auto flags = number<unsigned long>(10);
    Sample stack{11};
    Sample parent_tid{12};
    Sample child_tid{13};
    const auto tls = number<unsigned long>(14);
    mock().expectOneCall("clone")
        .withParameter("flags", expected(flags))
        .withParameter("stack", static_cast<void*>(stack.place()))
        .withParameter("parent_tid", static_cast<void*>(parent_tid.place()))
        .withParameter("child_tid", static_cast<void*>(child_tid.place()))
        .withParameter("tls", expected(tls))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_clone, flags, stack.as<void *>(), parent_tid.as<int *>(), child_tid.as<int *>(), tls));
    mock().expectOneCall("clone").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clone, flags, stack.as<void *>(), parent_tid.as<int *>(), child_tid.as<int *>(), tls));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_clone3
TEST(EverySyscall, clone3) {
    mock_calls({"clone3"});
    Sample cl_args{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("clone3")
        .withParameter("cl_args", cl_args.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_clone3, cl_args.as<struct clone_args *>(), size));
    mock().expectOneCall("clone3").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_clone3, cl_args.as<struct clone_args *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_close
TEST(EverySyscall, close) {
    mock_calls({"close"});
    const auto fd = number<int>(10);
    mock().expectOneCall("close")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_close, fd));
    mock().expectOneCall("close").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_close, fd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_close_range
TEST(EverySyscall, close_range) {
    mock_calls({"close_range"});
    const auto first = number<unsigned int>(10);
    const auto last = number<unsigned int>(11);
    const auto flags = number<int>(12);
    mock().expectOneCall("close_range")
        .withParameter("first", expected(first))
        .withParameter("last", expected(last))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_close_range, first, last, flags));
    mock().expectOneCall("close_range").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_close_range, first, last, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_connect
TEST(EverySyscall, connect) {
    mock_calls({"connect"});
    const auto sockfd = number<int>(10);
    Sample addr{11};
    const auto addrlen = number<socklen_t>(2);
    mock().expectOneCall("connect")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("addr", addr.before(), addrlen)
        .withParameter("addrlen", expected(addrlen))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_connect, sockfd, addr.as<const struct sockaddr *>(), addrlen));
    mock().expectOneCall("connect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_connect, sockfd, addr.as<const struct sockaddr *>(), addrlen));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_copy_file_range
TEST(EverySyscall, copy_file_range) {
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
    LONGS_EQUAL(7, ::syscall(SYS_copy_file_range, fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    off_in.check_written();
    off_out.check_written();
    mock().expectOneCall("copy_file_range").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_copy_file_range, fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_creat
TEST(EverySyscall, creat) {
    mock_calls({"creat"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("creat")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_creat, path, mode));
    mock().expectOneCall("creat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_creat, path, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_delete_module
TEST(EverySyscall, delete_module) {
    mock_calls({"delete_module"});
    const char* const name = "the name";
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("delete_module")
        .withParameter("name", name)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_delete_module, name, flags));
    mock().expectOneCall("delete_module").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_delete_module, name, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_dup
TEST(EverySyscall, dup) {
    mock_calls({"dup"});
    const auto oldfd = number<int>(10);
    mock().expectOneCall("dup")
        .withParameter("oldfd", expected(oldfd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_dup, oldfd));
    mock().expectOneCall("dup").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_dup, oldfd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_dup2
TEST(EverySyscall, dup2) {
    mock_calls({"dup2"});
    const auto oldfd = number<int>(10);
    const auto newfd = number<int>(11);
    mock().expectOneCall("dup2")
        .withParameter("oldfd", expected(oldfd))
        .withParameter("newfd", expected(newfd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_dup2, oldfd, newfd));
    mock().expectOneCall("dup2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_dup2, oldfd, newfd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_dup3
TEST(EverySyscall, dup3) {
    mock_calls({"dup3"});
    const auto oldfd = number<int>(10);
    const auto newfd = number<int>(11);
    const auto flags = number<int>(12);
    mock().expectOneCall("dup3")
        .withParameter("oldfd", expected(oldfd))
        .withParameter("newfd", expected(newfd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_dup3, oldfd, newfd, flags));
    mock().expectOneCall("dup3").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_dup3, oldfd, newfd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_epoll_create
TEST(EverySyscall, epoll_create) {
    mock_calls({"epoll_create"});
    const auto size = number<int>(10);
    mock().expectOneCall("epoll_create")
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_epoll_create, size));
    mock().expectOneCall("epoll_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_epoll_create, size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_epoll_create1
TEST(EverySyscall, epoll_create1) {
    mock_calls({"epoll_create1"});
    const auto flags = number<int>(10);
    mock().expectOneCall("epoll_create1")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_epoll_create1, flags));
    mock().expectOneCall("epoll_create1").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_epoll_create1, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_epoll_ctl
TEST(EverySyscall, epoll_ctl) {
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
    LONGS_EQUAL(7, ::syscall(SYS_epoll_ctl, epfd, op, fd, event.as<struct epoll_event *>()));
    mock().expectOneCall("epoll_ctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_epoll_ctl, epfd, op, fd, event.as<struct epoll_event *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_epoll_pwait
TEST(EverySyscall, epoll_pwait) {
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
    LONGS_EQUAL(7, ::syscall(SYS_epoll_pwait, epfd, events.as<struct epoll_event *>(), n, timeout, sigmask.as<const sigset_t *>()));
    events.check_written();
    mock().expectOneCall("epoll_pwait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_epoll_pwait, epfd, events.as<struct epoll_event *>(), n, timeout, sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_epoll_pwait2
TEST(EverySyscall, epoll_pwait2) {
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
    LONGS_EQUAL(7, ::syscall(SYS_epoll_pwait2, epfd, events.as<struct epoll_event *>(), n, timeout.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    events.check_written();
    mock().expectOneCall("epoll_pwait2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_epoll_pwait2, epfd, events.as<struct epoll_event *>(), n, timeout.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_epoll_wait
TEST(EverySyscall, epoll_wait) {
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
    LONGS_EQUAL(7, ::syscall(SYS_epoll_wait, epfd, events.as<struct epoll_event *>(), n, timeout));
    events.check_written();
    mock().expectOneCall("epoll_wait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_epoll_wait, epfd, events.as<struct epoll_event *>(), n, timeout));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_eventfd
TEST(EverySyscall, eventfd) {
    mock_calls({"eventfd"});
    const auto count = number<unsigned int>(10);
    mock().expectOneCall("eventfd")
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_eventfd, count));
    mock().expectOneCall("eventfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_eventfd, count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_eventfd2
TEST(EverySyscall, eventfd2) {
    mock_calls({"eventfd2"});
    const auto count = number<unsigned int>(10);
    const auto flags = number<int>(11);
    mock().expectOneCall("eventfd2")
        .withParameter("count", expected(count))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_eventfd2, count, flags));
    mock().expectOneCall("eventfd2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_eventfd2, count, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_execve
TEST(EverySyscall, execve) {
    mock_calls({"execve"});
    const char* const path = "the path";
    const List argv{"one", "two"};
    const List envp{"one", "two"};
    mock().expectOneCall("execve")
        .withParameter("path", path)
        .withParameterOfType("char *const []", "argv", argv.same())
        .withParameterOfType("char *const []", "envp", envp.same())
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_execve, path, argv.as<char *const *>(), envp.as<char *const *>()));
    mock().expectOneCall("execve").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_execve, path, argv.as<char *const *>(), envp.as<char *const *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_execveat
TEST(EverySyscall, execveat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_execveat, dirfd, path, argv.as<char *const *>(), envp.as<char *const *>(), flags));
    mock().expectOneCall("execveat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_execveat, dirfd, path, argv.as<char *const *>(), envp.as<char *const *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_faccessat
TEST(EverySyscall, faccessat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_faccessat, dirfd, path, mode, flags));
    mock().expectOneCall("faccessat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_faccessat, dirfd, path, mode, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_faccessat2
TEST(EverySyscall, faccessat2) {
    mock_calls({"faccessat2"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto mode = number<int>(12);
    const auto flags = number<int>(13);
    mock().expectOneCall("faccessat2")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_faccessat2, dirfd, path, mode, flags));
    mock().expectOneCall("faccessat2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_faccessat2, dirfd, path, mode, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fadvise64
TEST(EverySyscall, fadvise64) {
    mock_calls({"fadvise64"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto len = number<size_t>(12);
    const auto advice = number<int>(13);
    mock().expectOneCall("fadvise64")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("len", expected(len))
        .withParameter("advice", expected(advice))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fadvise64, fd, offset, len, advice));
    mock().expectOneCall("fadvise64").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fadvise64, fd, offset, len, advice));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fallocate
TEST(EverySyscall, fallocate) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fallocate, fd, mode, offset, size));
    mock().expectOneCall("fallocate").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fallocate, fd, mode, offset, size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fanotify_init
TEST(EverySyscall, fanotify_init) {
    mock_calls({"fanotify_init"});
    const auto flags = number<unsigned int>(10);
    const auto event_f_flags = number<unsigned int>(11);
    mock().expectOneCall("fanotify_init")
        .withParameter("flags", expected(flags))
        .withParameter("event_f_flags", expected(event_f_flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fanotify_init, flags, event_f_flags));
    mock().expectOneCall("fanotify_init").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fanotify_init, flags, event_f_flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fanotify_mark
TEST(EverySyscall, fanotify_mark) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fanotify_mark, fanotify_fd, flags, mask, dirfd, path));
    mock().expectOneCall("fanotify_mark").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fanotify_mark, fanotify_fd, flags, mask, dirfd, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fchdir
TEST(EverySyscall, fchdir) {
    mock_calls({"fchdir"});
    const auto fd = number<int>(10);
    mock().expectOneCall("fchdir")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fchdir, fd));
    mock().expectOneCall("fchdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fchdir, fd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fchmod
TEST(EverySyscall, fchmod) {
    mock_calls({"fchmod"});
    const auto fd = number<int>(10);
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("fchmod")
        .withParameter("fd", expected(fd))
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fchmod, fd, mode));
    mock().expectOneCall("fchmod").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fchmod, fd, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fchmodat
TEST(EverySyscall, fchmodat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fchmodat, dirfd, path, mode, flags));
    mock().expectOneCall("fchmodat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fchmodat, dirfd, path, mode, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fchmodat2
TEST(EverySyscall, fchmodat2) {
    mock_calls({"fchmodat2"});
    const auto dfd = number<int>(10);
    const char* const filename = "the filename";
    const auto mode = number<mode_t>(12);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("fchmodat2")
        .withParameter("dfd", expected(dfd))
        .withParameter("filename", filename)
        .withParameter("mode", expected(mode))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fchmodat2, dfd, filename, mode, flags));
    mock().expectOneCall("fchmodat2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fchmodat2, dfd, filename, mode, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fchown
TEST(EverySyscall, fchown) {
    mock_calls({"fchown"});
    const auto fd = number<int>(10);
    const auto owner = number<uid_t>(11);
    const auto group = number<gid_t>(12);
    mock().expectOneCall("fchown")
        .withParameter("fd", expected(fd))
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fchown, fd, owner, group));
    mock().expectOneCall("fchown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fchown, fd, owner, group));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fchownat
TEST(EverySyscall, fchownat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fchownat, dirfd, path, owner, group, flags));
    mock().expectOneCall("fchownat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fchownat, dirfd, path, owner, group, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fcntl
TEST(EverySyscall, fcntl) {
    mock_calls({"fcntl"});
    const auto fd = number<int>(10);
    const auto op = number<int>(11);
    const auto arg = number<unsigned long>(12);
    mock().expectOneCall("fcntl")
        .withParameter("fd", expected(fd))
        .withParameter("op", expected(op))
        .withParameter("arg", expected(arg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fcntl, fd, op, arg));
    mock().expectOneCall("fcntl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fcntl, fd, op, arg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fdatasync
TEST(EverySyscall, fdatasync) {
    mock_calls({"fdatasync"});
    const auto fd = number<int>(10);
    mock().expectOneCall("fdatasync")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fdatasync, fd));
    mock().expectOneCall("fdatasync").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fdatasync, fd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fgetxattr
TEST(EverySyscall, fgetxattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fgetxattr, fd, name, value.as<void *>(), size));
    value.check_written();
    mock().expectOneCall("fgetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fgetxattr, fd, name, value.as<void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_file_getattr
TEST(EverySyscall, file_getattr) {
    mock_calls({"file_getattr"});
    const auto dfd = number<int>(10);
    const char* const filename = "the filename";
    Sample ufattr{12};
    const auto usize = number<size_t>(13);
    const auto at_flags = number<unsigned int>(14);
    mock().expectOneCall("file_getattr")
        .withParameter("dfd", expected(dfd))
        .withParameter("filename", filename)
        .withOutputParameterReturning("ufattr", ufattr.after(), Sample::size)
        .withParameter("usize", expected(usize))
        .withParameter("at_flags", expected(at_flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_file_getattr, dfd, filename, ufattr.as<struct file_attr *>(), usize, at_flags));
    ufattr.check_written();
    mock().expectOneCall("file_getattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_file_getattr, dfd, filename, ufattr.as<struct file_attr *>(), usize, at_flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_file_setattr
TEST(EverySyscall, file_setattr) {
    mock_calls({"file_setattr"});
    const auto dfd = number<int>(10);
    const char* const filename = "the filename";
    Sample ufattr{12};
    const auto usize = number<size_t>(2);
    const auto at_flags = number<unsigned int>(14);
    mock().expectOneCall("file_setattr")
        .withParameter("dfd", expected(dfd))
        .withParameter("filename", filename)
        .withParameter("ufattr", ufattr.before(), usize)
        .withParameter("usize", expected(usize))
        .withParameter("at_flags", expected(at_flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_file_setattr, dfd, filename, ufattr.as<const struct file_attr *>(), usize, at_flags));
    mock().expectOneCall("file_setattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_file_setattr, dfd, filename, ufattr.as<const struct file_attr *>(), usize, at_flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_finit_module
TEST(EverySyscall, finit_module) {
    mock_calls({"finit_module"});
    const auto fd = number<int>(10);
    const char* const param_values = "the param_values";
    const auto flags = number<int>(12);
    mock().expectOneCall("finit_module")
        .withParameter("fd", expected(fd))
        .withParameter("param_values", param_values)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_finit_module, fd, param_values, flags));
    mock().expectOneCall("finit_module").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_finit_module, fd, param_values, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_flistxattr
TEST(EverySyscall, flistxattr) {
    mock_calls({"flistxattr"});
    const auto fd = number<int>(10);
    Sample list{11};
    const auto size = number<size_t>(12);
    mock().expectOneCall("flistxattr")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_flistxattr, fd, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("flistxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_flistxattr, fd, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_flock
TEST(EverySyscall, flock) {
    mock_calls({"flock"});
    const auto fd = number<int>(10);
    const auto op = number<int>(11);
    mock().expectOneCall("flock")
        .withParameter("fd", expected(fd))
        .withParameter("op", expected(op))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_flock, fd, op));
    mock().expectOneCall("flock").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_flock, fd, op));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fork
TEST(EverySyscall, fork) {
    mock_calls({"fork"});
    mock().expectOneCall("fork")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fork));
    mock().expectOneCall("fork").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fork));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fremovexattr
TEST(EverySyscall, fremovexattr) {
    mock_calls({"fremovexattr"});
    const auto fd = number<int>(10);
    const char* const name = "the name";
    mock().expectOneCall("fremovexattr")
        .withParameter("fd", expected(fd))
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fremovexattr, fd, name));
    mock().expectOneCall("fremovexattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fremovexattr, fd, name));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fsconfig
TEST(EverySyscall, fsconfig) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fsconfig, fd, cmd, key, value.as<const void *>(), aux));
    mock().expectOneCall("fsconfig").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fsconfig, fd, cmd, key, value.as<const void *>(), aux));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fsetxattr
TEST(EverySyscall, fsetxattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_fsetxattr, fd, name, value.as<const void *>(), size, flags));
    mock().expectOneCall("fsetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fsetxattr, fd, name, value.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fsmount
TEST(EverySyscall, fsmount) {
    mock_calls({"fsmount"});
    const auto fsfd = number<int>(10);
    const auto flags = number<unsigned int>(11);
    const auto attr_flags = number<unsigned int>(12);
    mock().expectOneCall("fsmount")
        .withParameter("fsfd", expected(fsfd))
        .withParameter("flags", expected(flags))
        .withParameter("attr_flags", expected(attr_flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fsmount, fsfd, flags, attr_flags));
    mock().expectOneCall("fsmount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fsmount, fsfd, flags, attr_flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fsopen
TEST(EverySyscall, fsopen) {
    mock_calls({"fsopen"});
    const char* const fsname = "the fsname";
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("fsopen")
        .withParameter("fsname", fsname)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fsopen, fsname, flags));
    mock().expectOneCall("fsopen").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fsopen, fsname, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fspick
TEST(EverySyscall, fspick) {
    mock_calls({"fspick"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("fspick")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fspick, dirfd, path, flags));
    mock().expectOneCall("fspick").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fspick, dirfd, path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fstat
TEST(EverySyscall, fstat) {
    mock_calls({"fstat"});
    const auto fd = number<int>(10);
    Sample statbuf{11};
    mock().expectOneCall("fstat")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fstat, fd, statbuf.as<struct stat *>()));
    statbuf.check_written();
    mock().expectOneCall("fstat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fstat, fd, statbuf.as<struct stat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fstatfs
TEST(EverySyscall, fstatfs) {
    mock_calls({"fstatfs"});
    const auto fd = number<int>(10);
    Sample buf{11};
    mock().expectOneCall("fstatfs")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fstatfs, fd, buf.as<struct statfs *>()));
    buf.check_written();
    mock().expectOneCall("fstatfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fstatfs, fd, buf.as<struct statfs *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_fsync
TEST(EverySyscall, fsync) {
    mock_calls({"fsync"});
    const auto fd = number<int>(10);
    mock().expectOneCall("fsync")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_fsync, fd));
    mock().expectOneCall("fsync").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_fsync, fd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ftruncate
TEST(EverySyscall, ftruncate) {
    mock_calls({"ftruncate"});
    const auto fd = number<int>(10);
    const auto length = number<off_t>(11);
    mock().expectOneCall("ftruncate")
        .withParameter("fd", expected(fd))
        .withParameter("length", expected(length))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ftruncate, fd, length));
    mock().expectOneCall("ftruncate").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ftruncate, fd, length));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_futex
TEST(EverySyscall, futex) {
    mock_calls({"futex"});
    Sample uaddr{10};
    const auto op = number<int>(11);
    const auto val = number<uint32_t>(12);
    Sample timeout{13};
    Sample uaddr2{14};
    const auto val3 = number<uint32_t>(15);
    mock().expectOneCall("futex")
        .withParameter("uaddr", static_cast<void*>(uaddr.place()))
        .withParameter("op", expected(op))
        .withParameter("val", expected(val))
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withParameter("uaddr2", static_cast<void*>(uaddr2.place()))
        .withParameter("val3", expected(val3))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_futex, uaddr.as<uint32_t *>(), op, val, timeout.as<const struct timespec *>(), uaddr2.as<uint32_t *>(), val3));
    mock().expectOneCall("futex").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_futex, uaddr.as<uint32_t *>(), op, val, timeout.as<const struct timespec *>(), uaddr2.as<uint32_t *>(), val3));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_futex_requeue
TEST(EverySyscall, futex_requeue) {
    mock_calls({"futex_requeue"});
    Sample waiters{10};
    const auto flags = number<unsigned int>(11);
    const auto nr_wake = number<int>(12);
    const auto nr_requeue = number<int>(13);
    mock().expectOneCall("futex_requeue")
        .withParameter("waiters", waiters.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct futex_waitv *>))
        .withParameter("flags", expected(flags))
        .withParameter("nr_wake", expected(nr_wake))
        .withParameter("nr_requeue", expected(nr_requeue))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_futex_requeue, waiters.as<const struct futex_waitv *>(), flags, nr_wake, nr_requeue));
    mock().expectOneCall("futex_requeue").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_futex_requeue, waiters.as<const struct futex_waitv *>(), flags, nr_wake, nr_requeue));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_futex_wait
TEST(EverySyscall, futex_wait) {
    mock_calls({"futex_wait"});
    Sample uaddr{10};
    const auto val = number<unsigned long>(11);
    const auto mask = number<unsigned long>(12);
    const auto flags = number<unsigned int>(13);
    Sample timeout{14};
    const auto clockid = number<clockid_t>(15);
    mock().expectOneCall("futex_wait")
        .withParameter("uaddr", static_cast<void*>(uaddr.place()))
        .withParameter("val", expected(val))
        .withParameter("mask", expected(mask))
        .withParameter("flags", expected(flags))
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct __kernel_timespec *>))
        .withParameter("clockid", expected(clockid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_futex_wait, uaddr.as<void *>(), val, mask, flags, timeout.as<const struct __kernel_timespec *>(), clockid));
    mock().expectOneCall("futex_wait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_futex_wait, uaddr.as<void *>(), val, mask, flags, timeout.as<const struct __kernel_timespec *>(), clockid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_futex_waitv
TEST(EverySyscall, futex_waitv) {
    mock_calls({"futex_waitv"});
    Sample waiters{10};
    const auto nr_futexes = number<unsigned int>(2);
    const auto flags = number<unsigned int>(12);
    Sample timeout{13};
    const auto clockid = number<clockid_t>(14);
    mock().expectOneCall("futex_waitv")
        .withParameter("waiters", waiters.before(), static_cast<std::size_t>(nr_futexes) * sizeof(std::remove_pointer_t<const struct futex_waitv *>))
        .withParameter("nr_futexes", expected(nr_futexes))
        .withParameter("flags", expected(flags))
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<const struct __kernel_timespec *>))
        .withParameter("clockid", expected(clockid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_futex_waitv, waiters.as<const struct futex_waitv *>(), nr_futexes, flags, timeout.as<const struct __kernel_timespec *>(), clockid));
    mock().expectOneCall("futex_waitv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_futex_waitv, waiters.as<const struct futex_waitv *>(), nr_futexes, flags, timeout.as<const struct __kernel_timespec *>(), clockid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_futex_wake
TEST(EverySyscall, futex_wake) {
    mock_calls({"futex_wake"});
    Sample uaddr{10};
    const auto mask = number<unsigned long>(11);
    const auto nr = number<int>(12);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("futex_wake")
        .withParameter("uaddr", static_cast<void*>(uaddr.place()))
        .withParameter("mask", expected(mask))
        .withParameter("nr", expected(nr))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_futex_wake, uaddr.as<void *>(), mask, nr, flags));
    mock().expectOneCall("futex_wake").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_futex_wake, uaddr.as<void *>(), mask, nr, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_futimesat
TEST(EverySyscall, futimesat) {
    mock_calls({"futimesat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    Sample times{12};
    mock().expectOneCall("futimesat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("times", times.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct timeval *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_futimesat, dirfd, path, times.as<const struct timeval *>()));
    mock().expectOneCall("futimesat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_futimesat, dirfd, path, times.as<const struct timeval *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_get_mempolicy
TEST(EverySyscall, get_mempolicy) {
    mock_calls({"get_mempolicy"});
    Sample mode{10};
    Sample nodemask{11};
    const auto maxnode = number<unsigned long>(2);
    Sample addr{13};
    const auto flags = number<unsigned long>(14);
    mock().expectOneCall("get_mempolicy")
        .withOutputParameterReturning("mode", mode.after(), Sample::size)
        .withOutputParameterReturning("nodemask", nodemask.after(), Sample::size)
        .withParameter("maxnode", expected(maxnode))
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_get_mempolicy, mode.as<int *>(), nodemask.as<unsigned long *>(), maxnode, addr.as<void *>(), flags));
    mode.check_written();
    nodemask.check_written();
    mock().expectOneCall("get_mempolicy").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_get_mempolicy, mode.as<int *>(), nodemask.as<unsigned long *>(), maxnode, addr.as<void *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_get_robust_list
TEST(EverySyscall, get_robust_list) {
    mock_calls({"get_robust_list"});
    const auto pid = number<int>(10);
    Sample head_ptr{11};
    Sample sizep{12};
    mock().expectOneCall("get_robust_list")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("head_ptr", head_ptr.after(), Sample::size)
        .withOutputParameterReturning("sizep", sizep.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_get_robust_list, pid, head_ptr.as<struct robust_list_head **>(), sizep.as<size_t *>()));
    head_ptr.check_written();
    sizep.check_written();
    mock().expectOneCall("get_robust_list").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_get_robust_list, pid, head_ptr.as<struct robust_list_head **>(), sizep.as<size_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_get_thread_area
TEST(EverySyscall, get_thread_area) {
    mock_calls({"get_thread_area"});
    mock().expectOneCall("get_thread_area")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_get_thread_area));
    mock().expectOneCall("get_thread_area").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_get_thread_area));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getcpu
TEST(EverySyscall, getcpu) {
    mock_calls({"getcpu"});
    Sample cpu{10};
    Sample node{11};
    mock().expectOneCall("getcpu")
        .withOutputParameterReturning("cpu", cpu.after(), Sample::size)
        .withOutputParameterReturning("node", node.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getcpu, cpu.as<unsigned int *>(), node.as<unsigned int *>()));
    cpu.check_written();
    node.check_written();
    mock().expectOneCall("getcpu").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getcpu, cpu.as<unsigned int *>(), node.as<unsigned int *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getcwd
TEST(EverySyscall, getcwd) {
    mock_calls({"getcwd"});
    Sample buf{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("getcwd")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getcwd, buf.as<char *>(), size));
    buf.check_written();
    mock().expectOneCall("getcwd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getcwd, buf.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getdents
TEST(EverySyscall, getdents) {
    mock_calls({"getdents"});
    const auto fd = number<unsigned int>(10);
    Sample dirp{11};
    const auto count = number<unsigned int>(12);
    mock().expectOneCall("getdents")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("dirp", dirp.after(), Sample::size)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getdents, fd, dirp.as<struct linux_dirent *>(), count));
    dirp.check_written();
    mock().expectOneCall("getdents").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getdents, fd, dirp.as<struct linux_dirent *>(), count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getdents64
TEST(EverySyscall, getdents64) {
    mock_calls({"getdents64"});
    const auto fd = number<int>(10);
    Sample dirp{11};
    const auto count = number<size_t>(2);
    mock().expectOneCall("getdents64")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("dirp", dirp.after(), Sample::size)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getdents64, fd, dirp.as<void *>(), count));
    dirp.check_written();
    mock().expectOneCall("getdents64").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getdents64, fd, dirp.as<void *>(), count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getegid
TEST(EverySyscall, getegid) {
    mock_calls({"getegid"});
    mock().expectOneCall("getegid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getegid));
    mock().expectOneCall("getegid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getegid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_geteuid
TEST(EverySyscall, geteuid) {
    mock_calls({"geteuid"});
    mock().expectOneCall("geteuid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_geteuid));
    mock().expectOneCall("geteuid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_geteuid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getgid
TEST(EverySyscall, getgid) {
    mock_calls({"getgid"});
    mock().expectOneCall("getgid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getgid));
    mock().expectOneCall("getgid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getgid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getgroups
TEST(EverySyscall, getgroups) {
    mock_calls({"getgroups"});
    const auto size = number<int>(2);
    Sample list{11};
    mock().expectOneCall("getgroups")
        .withParameter("size", expected(size))
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getgroups, size, list.as<gid_t *>()));
    list.check_written();
    mock().expectOneCall("getgroups").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getgroups, size, list.as<gid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getitimer
TEST(EverySyscall, getitimer) {
    mock_calls({"getitimer"});
    const auto which = number<__itimer_which_t>(10);
    Sample curr_value{11};
    mock().expectOneCall("getitimer")
        .withParameter("which", expected(which))
        .withOutputParameterReturning("curr_value", curr_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getitimer, which, curr_value.as<struct itimerval *>()));
    curr_value.check_written();
    mock().expectOneCall("getitimer").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getitimer, which, curr_value.as<struct itimerval *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getpeername
TEST(EverySyscall, getpeername) {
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
    LONGS_EQUAL(7, ::syscall(SYS_getpeername, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("getpeername").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getpeername, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getpgid
TEST(EverySyscall, getpgid) {
    mock_calls({"getpgid"});
    const auto pid = number<pid_t>(10);
    mock().expectOneCall("getpgid")
        .withParameter("pid", expected(pid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getpgid, pid));
    mock().expectOneCall("getpgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getpgid, pid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getpgrp
TEST(EverySyscall, getpgrp) {
    mock_calls({"getpgrp"});
    mock().expectOneCall("getpgrp")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getpgrp));
    mock().expectOneCall("getpgrp").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getpgrp));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getpid
TEST(EverySyscall, getpid) {
    mock_calls({"getpid"});
    mock().expectOneCall("getpid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getpid));
    mock().expectOneCall("getpid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getpid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getppid
TEST(EverySyscall, getppid) {
    mock_calls({"getppid"});
    mock().expectOneCall("getppid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getppid));
    mock().expectOneCall("getppid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getppid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getpriority
TEST(EverySyscall, getpriority) {
    mock_calls({"getpriority"});
    const auto which = number<__priority_which_t>(10);
    const auto who = number<id_t>(11);
    mock().expectOneCall("getpriority")
        .withParameter("which", expected(which))
        .withParameter("who", expected(who))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getpriority, which, who));
    mock().expectOneCall("getpriority").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getpriority, which, who));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getrandom
TEST(EverySyscall, getrandom) {
    mock_calls({"getrandom"});
    Sample buf{10};
    const auto size = number<size_t>(2);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("getrandom")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getrandom, buf.as<void *>(), size, flags));
    buf.check_written();
    mock().expectOneCall("getrandom").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getrandom, buf.as<void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getresgid
TEST(EverySyscall, getresgid) {
    mock_calls({"getresgid"});
    Sample rgid{10};
    Sample egid{11};
    Sample sgid{12};
    mock().expectOneCall("getresgid")
        .withOutputParameterReturning("rgid", rgid.after(), Sample::size)
        .withOutputParameterReturning("egid", egid.after(), Sample::size)
        .withOutputParameterReturning("sgid", sgid.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getresgid, rgid.as<gid_t *>(), egid.as<gid_t *>(), sgid.as<gid_t *>()));
    rgid.check_written();
    egid.check_written();
    sgid.check_written();
    mock().expectOneCall("getresgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getresgid, rgid.as<gid_t *>(), egid.as<gid_t *>(), sgid.as<gid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getresuid
TEST(EverySyscall, getresuid) {
    mock_calls({"getresuid"});
    Sample ruid{10};
    Sample euid{11};
    Sample suid{12};
    mock().expectOneCall("getresuid")
        .withOutputParameterReturning("ruid", ruid.after(), Sample::size)
        .withOutputParameterReturning("euid", euid.after(), Sample::size)
        .withOutputParameterReturning("suid", suid.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getresuid, ruid.as<uid_t *>(), euid.as<uid_t *>(), suid.as<uid_t *>()));
    ruid.check_written();
    euid.check_written();
    suid.check_written();
    mock().expectOneCall("getresuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getresuid, ruid.as<uid_t *>(), euid.as<uid_t *>(), suid.as<uid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getrlimit
TEST(EverySyscall, getrlimit) {
    mock_calls({"getrlimit"});
    const auto resource = number<__rlimit_resource_t>(10);
    Sample rlim{11};
    mock().expectOneCall("getrlimit")
        .withParameter("resource", expected(resource))
        .withOutputParameterReturning("rlim", rlim.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getrlimit, resource, rlim.as<struct rlimit *>()));
    rlim.check_written();
    mock().expectOneCall("getrlimit").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getrlimit, resource, rlim.as<struct rlimit *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getrusage
TEST(EverySyscall, getrusage) {
    mock_calls({"getrusage"});
    const auto who = number<__rusage_who_t>(10);
    Sample usage{11};
    mock().expectOneCall("getrusage")
        .withParameter("who", expected(who))
        .withOutputParameterReturning("usage", usage.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getrusage, who, usage.as<struct rusage *>()));
    usage.check_written();
    mock().expectOneCall("getrusage").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getrusage, who, usage.as<struct rusage *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getsid
TEST(EverySyscall, getsid) {
    mock_calls({"getsid"});
    const auto pid = number<pid_t>(10);
    mock().expectOneCall("getsid")
        .withParameter("pid", expected(pid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getsid, pid));
    mock().expectOneCall("getsid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getsid, pid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getsockname
TEST(EverySyscall, getsockname) {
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
    LONGS_EQUAL(7, ::syscall(SYS_getsockname, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("getsockname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getsockname, sockfd, addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getsockopt
TEST(EverySyscall, getsockopt) {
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
    LONGS_EQUAL(7, ::syscall(SYS_getsockopt, sockfd, level, optname, optval.as<void *>(), optlen.as<socklen_t *>()));
    optval.check_written();
    optlen.check_written();
    mock().expectOneCall("getsockopt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getsockopt, sockfd, level, optname, optval.as<void *>(), optlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_gettid
TEST(EverySyscall, gettid) {
    mock_calls({"gettid"});
    mock().expectOneCall("gettid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_gettid));
    mock().expectOneCall("gettid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_gettid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_gettimeofday
TEST(EverySyscall, gettimeofday) {
    mock_calls({"gettimeofday"});
    Sample tv{10};
    Sample tz{11};
    mock().expectOneCall("gettimeofday")
        .withOutputParameterReturning("tv", tv.after(), Sample::size)
        .withParameter("tz", static_cast<void*>(tz.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_gettimeofday, tv.as<struct timeval *>(), tz.as<void *>()));
    tv.check_written();
    mock().expectOneCall("gettimeofday").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_gettimeofday, tv.as<struct timeval *>(), tz.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getuid
TEST(EverySyscall, getuid) {
    mock_calls({"getuid"});
    mock().expectOneCall("getuid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getuid));
    mock().expectOneCall("getuid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getuid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getxattr
TEST(EverySyscall, getxattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_getxattr, path, name, value.as<void *>(), size));
    value.check_written();
    mock().expectOneCall("getxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getxattr, path, name, value.as<void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_getxattrat
TEST(EverySyscall, getxattrat) {
    mock_calls({"getxattrat"});
    const auto dfd = number<int>(10);
    const char* const pathname = "the pathname";
    const auto at_flags = number<unsigned int>(12);
    const char* const name = "the name";
    Sample uargs{14};
    const auto usize = number<size_t>(2);
    mock().expectOneCall("getxattrat")
        .withParameter("dfd", expected(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", expected(at_flags))
        .withParameter("name", name)
        .withParameter("uargs", uargs.before(), usize)
        .withParameter("usize", expected(usize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_getxattrat, dfd, pathname, at_flags, name, uargs.as<struct xattr_args *>(), usize));
    mock().expectOneCall("getxattrat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_getxattrat, dfd, pathname, at_flags, name, uargs.as<struct xattr_args *>(), usize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_init_module
TEST(EverySyscall, init_module) {
    mock_calls({"init_module"});
    Sample module_image{10};
    const auto size = number<unsigned long>(2);
    const char* const param_values = "the param_values";
    mock().expectOneCall("init_module")
        .withParameter("module_image", module_image.before(), size)
        .withParameter("size", expected(size))
        .withParameter("param_values", param_values)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_init_module, module_image.as<void *>(), size, param_values));
    mock().expectOneCall("init_module").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_init_module, module_image.as<void *>(), size, param_values));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_inotify_add_watch
TEST(EverySyscall, inotify_add_watch) {
    mock_calls({"inotify_add_watch"});
    const auto fd = number<int>(10);
    const char* const path = "the path";
    const auto mask = number<uint32_t>(12);
    mock().expectOneCall("inotify_add_watch")
        .withParameter("fd", expected(fd))
        .withParameter("path", path)
        .withParameter("mask", expected(mask))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_inotify_add_watch, fd, path, mask));
    mock().expectOneCall("inotify_add_watch").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_inotify_add_watch, fd, path, mask));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_inotify_init
TEST(EverySyscall, inotify_init) {
    mock_calls({"inotify_init"});
    mock().expectOneCall("inotify_init")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_inotify_init));
    mock().expectOneCall("inotify_init").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_inotify_init));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_inotify_init1
TEST(EverySyscall, inotify_init1) {
    mock_calls({"inotify_init1"});
    const auto flags = number<int>(10);
    mock().expectOneCall("inotify_init1")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_inotify_init1, flags));
    mock().expectOneCall("inotify_init1").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_inotify_init1, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_inotify_rm_watch
TEST(EverySyscall, inotify_rm_watch) {
    mock_calls({"inotify_rm_watch"});
    const auto fd = number<int>(10);
    const auto wd = number<int>(11);
    mock().expectOneCall("inotify_rm_watch")
        .withParameter("fd", expected(fd))
        .withParameter("wd", expected(wd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_inotify_rm_watch, fd, wd));
    mock().expectOneCall("inotify_rm_watch").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_inotify_rm_watch, fd, wd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_cancel
TEST(EverySyscall, io_cancel) {
    mock_calls({"io_cancel"});
    const auto ctx_id = number<aio_context_t>(10);
    Sample iocb{11};
    Sample result{12};
    mock().expectOneCall("io_cancel")
        .withParameter("ctx_id", expected(ctx_id))
        .withParameter("iocb", iocb.before(), sizeof(std::remove_pointer_t<struct iocb *>))
        .withOutputParameterReturning("result", result.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_cancel, ctx_id, iocb.as<struct iocb *>(), result.as<struct io_event *>()));
    result.check_written();
    mock().expectOneCall("io_cancel").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_cancel, ctx_id, iocb.as<struct iocb *>(), result.as<struct io_event *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_destroy
TEST(EverySyscall, io_destroy) {
    mock_calls({"io_destroy"});
    const auto ctx_id = number<aio_context_t>(10);
    mock().expectOneCall("io_destroy")
        .withParameter("ctx_id", expected(ctx_id))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_destroy, ctx_id));
    mock().expectOneCall("io_destroy").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_destroy, ctx_id));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_getevents
TEST(EverySyscall, io_getevents) {
    mock_calls({"io_getevents"});
    const auto ctx_id = number<aio_context_t>(10);
    const auto min_nr = number<long>(11);
    const auto nr = number<long>(12);
    Sample events{13};
    Sample timeout{14};
    mock().expectOneCall("io_getevents")
        .withParameter("ctx_id", expected(ctx_id))
        .withParameter("min_nr", expected(min_nr))
        .withParameter("nr", expected(nr))
        .withOutputParameterReturning("events", events.after(), Sample::size)
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<struct timespec *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_getevents, ctx_id, min_nr, nr, events.as<struct io_event *>(), timeout.as<struct timespec *>()));
    events.check_written();
    mock().expectOneCall("io_getevents").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_getevents, ctx_id, min_nr, nr, events.as<struct io_event *>(), timeout.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_pgetevents
TEST(EverySyscall, io_pgetevents) {
    mock_calls({"io_pgetevents"});
    const auto ctx_id = number<aio_context_t>(10);
    const auto min_nr = number<long>(11);
    const auto nr = number<long>(12);
    Sample events{13};
    Sample timeout{14};
    Sample usig{15};
    mock().expectOneCall("io_pgetevents")
        .withParameter("ctx_id", expected(ctx_id))
        .withParameter("min_nr", expected(min_nr))
        .withParameter("nr", expected(nr))
        .withOutputParameterReturning("events", events.after(), Sample::size)
        .withParameter("timeout", timeout.before(), sizeof(std::remove_pointer_t<struct __kernel_timespec *>))
        .withParameter("usig", static_cast<const void*>(usig.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_pgetevents, ctx_id, min_nr, nr, events.as<struct io_event *>(), timeout.as<struct __kernel_timespec *>(), usig.as<const struct __aio_sigset *>()));
    events.check_written();
    mock().expectOneCall("io_pgetevents").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_pgetevents, ctx_id, min_nr, nr, events.as<struct io_event *>(), timeout.as<struct __kernel_timespec *>(), usig.as<const struct __aio_sigset *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_setup
TEST(EverySyscall, io_setup) {
    mock_calls({"io_setup"});
    const auto nr_events = number<unsigned int>(10);
    Sample ctx_idp{11};
    mock().expectOneCall("io_setup")
        .withParameter("nr_events", expected(nr_events))
        .withOutputParameterReturning("ctx_idp", ctx_idp.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_setup, nr_events, ctx_idp.as<aio_context_t *>()));
    ctx_idp.check_written();
    mock().expectOneCall("io_setup").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_setup, nr_events, ctx_idp.as<aio_context_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_submit
TEST(EverySyscall, io_submit) {
    mock_calls({"io_submit"});
    const auto ctx_id = number<aio_context_t>(10);
    const auto nr = number<long>(2);
    Sample iocbpp{12};
    mock().expectOneCall("io_submit")
        .withParameter("ctx_id", expected(ctx_id))
        .withParameter("nr", expected(nr))
        .withParameter("iocbpp", iocbpp.before(), static_cast<std::size_t>(nr) * sizeof(std::remove_pointer_t<struct iocb **>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_submit, ctx_id, nr, iocbpp.as<struct iocb **>()));
    mock().expectOneCall("io_submit").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_submit, ctx_id, nr, iocbpp.as<struct iocb **>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_uring_enter
TEST(EverySyscall, io_uring_enter) {
    mock_calls({"io_uring_enter"});
    const auto fd = number<unsigned int>(10);
    const auto to_submit = number<uint32_t>(11);
    const auto min_complete = number<uint32_t>(12);
    const auto flags = number<uint32_t>(13);
    Sample argp{14};
    const auto argsz = number<size_t>(15);
    mock().expectOneCall("io_uring_enter")
        .withParameter("fd", expected(fd))
        .withParameter("to_submit", expected(to_submit))
        .withParameter("min_complete", expected(min_complete))
        .withParameter("flags", expected(flags))
        .withParameter("argp", static_cast<const void*>(argp.place()))
        .withParameter("argsz", expected(argsz))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_uring_enter, fd, to_submit, min_complete, flags, argp.as<const void *>(), argsz));
    mock().expectOneCall("io_uring_enter").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_uring_enter, fd, to_submit, min_complete, flags, argp.as<const void *>(), argsz));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_uring_register
TEST(EverySyscall, io_uring_register) {
    mock_calls({"io_uring_register"});
    const auto fd = number<unsigned int>(10);
    const auto opcode = number<unsigned int>(11);
    Sample arg{12};
    const auto nr_args = number<unsigned int>(13);
    mock().expectOneCall("io_uring_register")
        .withParameter("fd", expected(fd))
        .withParameter("opcode", expected(opcode))
        .withParameter("arg", static_cast<void*>(arg.place()))
        .withParameter("nr_args", expected(nr_args))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_uring_register, fd, opcode, arg.as<void *>(), nr_args));
    mock().expectOneCall("io_uring_register").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_uring_register, fd, opcode, arg.as<void *>(), nr_args));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_io_uring_setup
TEST(EverySyscall, io_uring_setup) {
    mock_calls({"io_uring_setup"});
    const auto entries = number<uint32_t>(10);
    Sample params{11};
    mock().expectOneCall("io_uring_setup")
        .withParameter("entries", expected(entries))
        .withParameter("params", params.before(), sizeof(std::remove_pointer_t<struct io_uring_params *>))
        .withOutputParameterReturning("params", params.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_io_uring_setup, entries, params.as<struct io_uring_params *>()));
    params.check_written();
    mock().expectOneCall("io_uring_setup").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_io_uring_setup, entries, params.as<struct io_uring_params *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ioctl
TEST(EverySyscall, ioctl) {
    mock_calls({"ioctl"});
    const auto fd = number<int>(10);
    const auto op = number<unsigned int>(11);
    Sample argp{12};
    mock().expectOneCall("ioctl")
        .withParameter("fd", expected(fd))
        .withParameter("op", expected(op))
        .withParameter("argp", static_cast<void*>(argp.place()))
        .withOutputParameterReturning("argp", argp.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ioctl, fd, op, argp.as<void *>()));
    argp.check_written();
    mock().expectOneCall("ioctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ioctl, fd, op, argp.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ioperm
TEST(EverySyscall, ioperm) {
    mock_calls({"ioperm"});
    const auto from = number<unsigned long>(10);
    const auto num = number<unsigned long>(11);
    const auto turn_on = number<int>(12);
    mock().expectOneCall("ioperm")
        .withParameter("from", expected(from))
        .withParameter("num", expected(num))
        .withParameter("turn_on", expected(turn_on))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ioperm, from, num, turn_on));
    mock().expectOneCall("ioperm").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ioperm, from, num, turn_on));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_iopl
TEST(EverySyscall, iopl) {
    mock_calls({"iopl"});
    const auto level = number<int>(10);
    mock().expectOneCall("iopl")
        .withParameter("level", expected(level))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_iopl, level));
    mock().expectOneCall("iopl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_iopl, level));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ioprio_get
TEST(EverySyscall, ioprio_get) {
    mock_calls({"ioprio_get"});
    const auto which = number<int>(10);
    const auto who = number<int>(11);
    mock().expectOneCall("ioprio_get")
        .withParameter("which", expected(which))
        .withParameter("who", expected(who))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ioprio_get, which, who));
    mock().expectOneCall("ioprio_get").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ioprio_get, which, who));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ioprio_set
TEST(EverySyscall, ioprio_set) {
    mock_calls({"ioprio_set"});
    const auto which = number<int>(10);
    const auto who = number<int>(11);
    const auto ioprio = number<int>(12);
    mock().expectOneCall("ioprio_set")
        .withParameter("which", expected(which))
        .withParameter("who", expected(who))
        .withParameter("ioprio", expected(ioprio))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ioprio_set, which, who, ioprio));
    mock().expectOneCall("ioprio_set").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ioprio_set, which, who, ioprio));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_kcmp
TEST(EverySyscall, kcmp) {
    mock_calls({"kcmp"});
    const auto pid1 = number<pid_t>(10);
    const auto pid2 = number<pid_t>(11);
    const auto type = number<int>(12);
    const auto idx1 = number<unsigned long>(13);
    const auto idx2 = number<unsigned long>(14);
    mock().expectOneCall("kcmp")
        .withParameter("pid1", expected(pid1))
        .withParameter("pid2", expected(pid2))
        .withParameter("type", expected(type))
        .withParameter("idx1", expected(idx1))
        .withParameter("idx2", expected(idx2))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_kcmp, pid1, pid2, type, idx1, idx2));
    mock().expectOneCall("kcmp").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_kcmp, pid1, pid2, type, idx1, idx2));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_kexec_file_load
TEST(EverySyscall, kexec_file_load) {
    mock_calls({"kexec_file_load"});
    const auto kernel_fd = number<int>(10);
    const auto initrd_fd = number<int>(11);
    const auto cmdline_len = number<unsigned long>(2);
    Sample cmdline{13};
    const auto flags = number<unsigned long>(14);
    mock().expectOneCall("kexec_file_load")
        .withParameter("kernel_fd", expected(kernel_fd))
        .withParameter("initrd_fd", expected(initrd_fd))
        .withParameter("cmdline_len", expected(cmdline_len))
        .withParameter("cmdline", cmdline.before(), cmdline_len)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_kexec_file_load, kernel_fd, initrd_fd, cmdline_len, cmdline.as<const char *>(), flags));
    mock().expectOneCall("kexec_file_load").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_kexec_file_load, kernel_fd, initrd_fd, cmdline_len, cmdline.as<const char *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_kexec_load
TEST(EverySyscall, kexec_load) {
    mock_calls({"kexec_load"});
    const auto entry = number<unsigned long>(10);
    const auto nr_segments = number<unsigned long>(2);
    Sample segments{12};
    const auto flags = number<unsigned long>(13);
    mock().expectOneCall("kexec_load")
        .withParameter("entry", expected(entry))
        .withParameter("nr_segments", expected(nr_segments))
        .withParameter("segments", segments.before(), static_cast<std::size_t>(nr_segments) * sizeof(std::remove_pointer_t<struct kexec_segment *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_kexec_load, entry, nr_segments, segments.as<struct kexec_segment *>(), flags));
    mock().expectOneCall("kexec_load").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_kexec_load, entry, nr_segments, segments.as<struct kexec_segment *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_keyctl
TEST(EverySyscall, keyctl) {
    mock_calls({"keyctl"});
    const auto op = number<int>(10);
    const auto arg2 = number<unsigned long>(11);
    const auto arg3 = number<unsigned long>(12);
    const auto arg4 = number<unsigned long>(13);
    const auto arg5 = number<unsigned long>(14);
    mock().expectOneCall("keyctl")
        .withParameter("op", expected(op))
        .withParameter("arg2", expected(arg2))
        .withParameter("arg3", expected(arg3))
        .withParameter("arg4", expected(arg4))
        .withParameter("arg5", expected(arg5))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_keyctl, op, arg2, arg3, arg4, arg5));
    mock().expectOneCall("keyctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_keyctl, op, arg2, arg3, arg4, arg5));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_kill
TEST(EverySyscall, kill) {
    mock_calls({"kill"});
    const auto pid = number<pid_t>(10);
    const auto sig = number<int>(11);
    mock().expectOneCall("kill")
        .withParameter("pid", expected(pid))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_kill, pid, sig));
    mock().expectOneCall("kill").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_kill, pid, sig));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_landlock_add_rule
TEST(EverySyscall, landlock_add_rule) {
    mock_calls({"landlock_add_rule"});
    const auto ruleset_fd = number<int>(10);
    const auto rule_type = number<enum landlock_rule_type>(11);
    Sample rule_attr{12};
    const auto flags = number<uint32_t>(13);
    mock().expectOneCall("landlock_add_rule")
        .withParameter("ruleset_fd", expected(ruleset_fd))
        .withParameter("rule_type", expected(rule_type))
        .withParameter("rule_attr", static_cast<const void*>(rule_attr.place()))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_landlock_add_rule, ruleset_fd, rule_type, rule_attr.as<const void *>(), flags));
    mock().expectOneCall("landlock_add_rule").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_landlock_add_rule, ruleset_fd, rule_type, rule_attr.as<const void *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_landlock_create_ruleset
TEST(EverySyscall, landlock_create_ruleset) {
    mock_calls({"landlock_create_ruleset"});
    Sample attr{10};
    const auto size = number<size_t>(2);
    const auto flags = number<uint32_t>(12);
    mock().expectOneCall("landlock_create_ruleset")
        .withParameter("attr", attr.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_landlock_create_ruleset, attr.as<const struct landlock_ruleset_attr *>(), size, flags));
    mock().expectOneCall("landlock_create_ruleset").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_landlock_create_ruleset, attr.as<const struct landlock_ruleset_attr *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_landlock_restrict_self
TEST(EverySyscall, landlock_restrict_self) {
    mock_calls({"landlock_restrict_self"});
    const auto ruleset_fd = number<int>(10);
    const auto flags = number<uint32_t>(11);
    mock().expectOneCall("landlock_restrict_self")
        .withParameter("ruleset_fd", expected(ruleset_fd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_landlock_restrict_self, ruleset_fd, flags));
    mock().expectOneCall("landlock_restrict_self").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_landlock_restrict_self, ruleset_fd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lchown
TEST(EverySyscall, lchown) {
    mock_calls({"lchown"});
    const char* const path = "the path";
    const auto owner = number<uid_t>(11);
    const auto group = number<gid_t>(12);
    mock().expectOneCall("lchown")
        .withParameter("path", path)
        .withParameter("owner", expected(owner))
        .withParameter("group", expected(group))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lchown, path, owner, group));
    mock().expectOneCall("lchown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lchown, path, owner, group));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lgetxattr
TEST(EverySyscall, lgetxattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_lgetxattr, path, name, value.as<void *>(), size));
    value.check_written();
    mock().expectOneCall("lgetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lgetxattr, path, name, value.as<void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_link
TEST(EverySyscall, link) {
    mock_calls({"link"});
    const char* const oldpath = "the oldpath";
    const char* const newpath = "the newpath";
    mock().expectOneCall("link")
        .withParameter("oldpath", oldpath)
        .withParameter("newpath", newpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_link, oldpath, newpath));
    mock().expectOneCall("link").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_link, oldpath, newpath));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_linkat
TEST(EverySyscall, linkat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_linkat, olddirfd, oldpath, newdirfd, newpath, flags));
    mock().expectOneCall("linkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_linkat, olddirfd, oldpath, newdirfd, newpath, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_listen
TEST(EverySyscall, listen) {
    mock_calls({"listen"});
    const auto sockfd = number<int>(10);
    const auto backlog = number<int>(11);
    mock().expectOneCall("listen")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("backlog", expected(backlog))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_listen, sockfd, backlog));
    mock().expectOneCall("listen").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_listen, sockfd, backlog));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_listmount
TEST(EverySyscall, listmount) {
    mock_calls({"listmount"});
    Sample req{10};
    Sample mnt_ids{11};
    const auto n = number<size_t>(2);
    const auto flags = number<unsigned long>(13);
    mock().expectOneCall("listmount")
        .withParameter("req", req.before(), req.sized(24))
        .withOutputParameterReturning("mnt_ids", mnt_ids.after(), Sample::size)
        .withParameter("n", expected(n))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_listmount, req.as<struct mnt_id_req *>(), mnt_ids.as<uint64_t *>(), n, flags));
    mnt_ids.check_written();
    mock().expectOneCall("listmount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_listmount, req.as<struct mnt_id_req *>(), mnt_ids.as<uint64_t *>(), n, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_listns
TEST(EverySyscall, listns) {
    mock_calls({"listns"});
    Sample req{10};
    Sample ns_ids{11};
    const auto nr_ns_ids = number<size_t>(12);
    const auto flags = number<unsigned int>(13);
    mock().expectOneCall("listns")
        .withParameter("req", req.before(), req.sized(24))
        .withOutputParameterReturning("ns_ids", ns_ids.after(), Sample::size)
        .withParameter("nr_ns_ids", expected(nr_ns_ids))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_listns, req.as<const struct ns_id_req *>(), ns_ids.as<uint64_t *>(), nr_ns_ids, flags));
    ns_ids.check_written();
    mock().expectOneCall("listns").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_listns, req.as<const struct ns_id_req *>(), ns_ids.as<uint64_t *>(), nr_ns_ids, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_listxattr
TEST(EverySyscall, listxattr) {
    mock_calls({"listxattr"});
    const char* const path = "the path";
    Sample list{11};
    const auto size = number<size_t>(12);
    mock().expectOneCall("listxattr")
        .withParameter("path", path)
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_listxattr, path, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("listxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_listxattr, path, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_listxattrat
TEST(EverySyscall, listxattrat) {
    mock_calls({"listxattrat"});
    const auto dfd = number<int>(10);
    const char* const pathname = "the pathname";
    const auto at_flags = number<unsigned int>(12);
    Sample list{13};
    const auto size = number<size_t>(14);
    mock().expectOneCall("listxattrat")
        .withParameter("dfd", expected(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", expected(at_flags))
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_listxattrat, dfd, pathname, at_flags, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("listxattrat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_listxattrat, dfd, pathname, at_flags, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_llistxattr
TEST(EverySyscall, llistxattr) {
    mock_calls({"llistxattr"});
    const char* const path = "the path";
    Sample list{11};
    const auto size = number<size_t>(12);
    mock().expectOneCall("llistxattr")
        .withParameter("path", path)
        .withOutputParameterReturning("list", list.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_llistxattr, path, list.as<char *>(), size));
    list.check_written();
    mock().expectOneCall("llistxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_llistxattr, path, list.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lookup_dcookie
TEST(EverySyscall, lookup_dcookie) {
    mock_calls({"lookup_dcookie"});
    const auto cookie = number<uint64_t>(10);
    Sample buffer{11};
    const auto size = number<size_t>(2);
    mock().expectOneCall("lookup_dcookie")
        .withParameter("cookie", expected(cookie))
        .withOutputParameterReturning("buffer", buffer.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lookup_dcookie, cookie, buffer.as<char *>(), size));
    buffer.check_written();
    mock().expectOneCall("lookup_dcookie").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lookup_dcookie, cookie, buffer.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lremovexattr
TEST(EverySyscall, lremovexattr) {
    mock_calls({"lremovexattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    mock().expectOneCall("lremovexattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lremovexattr, path, name));
    mock().expectOneCall("lremovexattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lremovexattr, path, name));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lseek
TEST(EverySyscall, lseek) {
    mock_calls({"lseek"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto whence = number<int>(12);
    mock().expectOneCall("lseek")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("whence", expected(whence))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lseek, fd, offset, whence));
    mock().expectOneCall("lseek").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lseek, fd, offset, whence));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lsetxattr
TEST(EverySyscall, lsetxattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_lsetxattr, path, name, value.as<const void *>(), size, flags));
    mock().expectOneCall("lsetxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lsetxattr, path, name, value.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lsm_get_self_attr
TEST(EverySyscall, lsm_get_self_attr) {
    mock_calls({"lsm_get_self_attr"});
    const auto attr = number<unsigned int>(10);
    Sample ctx{11};
    Sample size{12};
    const auto flags = number<uint32_t>(13);
    mock().expectOneCall("lsm_get_self_attr")
        .withParameter("attr", expected(attr))
        .withOutputParameterReturning("ctx", ctx.after(), Sample::size)
        .withParameter("size", size.before(), sizeof(std::remove_pointer_t<uint32_t *>))
        .withOutputParameterReturning("size", size.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lsm_get_self_attr, attr, ctx.as<struct lsm_ctx *>(), size.as<uint32_t *>(), flags));
    ctx.check_written();
    size.check_written();
    mock().expectOneCall("lsm_get_self_attr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lsm_get_self_attr, attr, ctx.as<struct lsm_ctx *>(), size.as<uint32_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lsm_list_modules
TEST(EverySyscall, lsm_list_modules) {
    mock_calls({"lsm_list_modules"});
    Sample ids{10};
    Sample size{11};
    const auto flags = number<uint32_t>(12);
    mock().expectOneCall("lsm_list_modules")
        .withOutputParameterReturning("ids", ids.after(), Sample::size)
        .withParameter("size", size.before(), sizeof(std::remove_pointer_t<uint32_t *>))
        .withOutputParameterReturning("size", size.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lsm_list_modules, ids.as<uint64_t *>(), size.as<uint32_t *>(), flags));
    ids.check_written();
    size.check_written();
    mock().expectOneCall("lsm_list_modules").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lsm_list_modules, ids.as<uint64_t *>(), size.as<uint32_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lsm_set_self_attr
TEST(EverySyscall, lsm_set_self_attr) {
    mock_calls({"lsm_set_self_attr"});
    const auto attr = number<unsigned int>(10);
    Sample ctx{11};
    const auto size = number<uint32_t>(2);
    const auto flags = number<uint32_t>(13);
    mock().expectOneCall("lsm_set_self_attr")
        .withParameter("attr", expected(attr))
        .withParameter("ctx", ctx.before(), size)
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lsm_set_self_attr, attr, ctx.as<const struct lsm_ctx *>(), size, flags));
    mock().expectOneCall("lsm_set_self_attr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lsm_set_self_attr, attr, ctx.as<const struct lsm_ctx *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_lstat
TEST(EverySyscall, lstat) {
    mock_calls({"lstat"});
    const char* const path = "the path";
    Sample statbuf{11};
    mock().expectOneCall("lstat")
        .withParameter("path", path)
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_lstat, path, statbuf.as<struct stat *>()));
    statbuf.check_written();
    mock().expectOneCall("lstat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_lstat, path, statbuf.as<struct stat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_madvise
TEST(EverySyscall, madvise) {
    mock_calls({"madvise"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto advice = number<int>(12);
    mock().expectOneCall("madvise")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("advice", expected(advice))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_madvise, addr.as<void *>(), size, advice));
    mock().expectOneCall("madvise").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_madvise, addr.as<void *>(), size, advice));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_map_shadow_stack
TEST(EverySyscall, map_shadow_stack) {
    mock_calls({"map_shadow_stack"});
    const auto addr = number<unsigned long>(10);
    const auto size = number<unsigned long>(11);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("map_shadow_stack")
        .withParameter("addr", expected(addr))
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_map_shadow_stack, addr, size, flags));
    mock().expectOneCall("map_shadow_stack").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_map_shadow_stack, addr, size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mbind
TEST(EverySyscall, mbind) {
    mock_calls({"mbind"});
    Sample addr{10};
    const auto size = number<unsigned long>(11);
    const auto mode = number<int>(12);
    Sample nodemask{13};
    const auto maxnode = number<unsigned long>(2);
    const auto flags = number<unsigned int>(15);
    mock().expectOneCall("mbind")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("mode", expected(mode))
        .withParameter("nodemask", nodemask.before(), longs(maxnode) * sizeof(std::remove_pointer_t<const unsigned long *>))
        .withParameter("maxnode", expected(maxnode))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mbind, addr.as<void *>(), size, mode, nodemask.as<const unsigned long *>(), maxnode, flags));
    mock().expectOneCall("mbind").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mbind, addr.as<void *>(), size, mode, nodemask.as<const unsigned long *>(), maxnode, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_membarrier
TEST(EverySyscall, membarrier) {
    mock_calls({"membarrier"});
    const auto cmd = number<int>(10);
    const auto flags = number<unsigned int>(11);
    const auto cpu_id = number<int>(12);
    mock().expectOneCall("membarrier")
        .withParameter("cmd", expected(cmd))
        .withParameter("flags", expected(flags))
        .withParameter("cpu_id", expected(cpu_id))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_membarrier, cmd, flags, cpu_id));
    mock().expectOneCall("membarrier").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_membarrier, cmd, flags, cpu_id));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_memfd_create
TEST(EverySyscall, memfd_create) {
    mock_calls({"memfd_create"});
    const char* const name = "the name";
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("memfd_create")
        .withParameter("name", name)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_memfd_create, name, flags));
    mock().expectOneCall("memfd_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_memfd_create, name, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_memfd_secret
TEST(EverySyscall, memfd_secret) {
    mock_calls({"memfd_secret"});
    const auto flags = number<unsigned int>(10);
    mock().expectOneCall("memfd_secret")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_memfd_secret, flags));
    mock().expectOneCall("memfd_secret").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_memfd_secret, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_migrate_pages
TEST(EverySyscall, migrate_pages) {
    mock_calls({"migrate_pages"});
    const auto pid = number<int>(10);
    const auto maxnode = number<unsigned long>(2);
    Sample old_nodes{12};
    Sample new_nodes{13};
    mock().expectOneCall("migrate_pages")
        .withParameter("pid", expected(pid))
        .withParameter("maxnode", expected(maxnode))
        .withParameter("old_nodes", old_nodes.before(), longs(maxnode) * sizeof(std::remove_pointer_t<const unsigned long *>))
        .withParameter("new_nodes", new_nodes.before(), longs(maxnode) * sizeof(std::remove_pointer_t<const unsigned long *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_migrate_pages, pid, maxnode, old_nodes.as<const unsigned long *>(), new_nodes.as<const unsigned long *>()));
    mock().expectOneCall("migrate_pages").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_migrate_pages, pid, maxnode, old_nodes.as<const unsigned long *>(), new_nodes.as<const unsigned long *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mincore
TEST(EverySyscall, mincore) {
    mock_calls({"mincore"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    Sample vec{12};
    mock().expectOneCall("mincore")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .withOutputParameterReturning("vec", vec.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mincore, addr.as<void *>(), length, vec.as<unsigned char *>()));
    vec.check_written();
    mock().expectOneCall("mincore").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mincore, addr.as<void *>(), length, vec.as<unsigned char *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mkdir
TEST(EverySyscall, mkdir) {
    mock_calls({"mkdir"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    mock().expectOneCall("mkdir")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mkdir, path, mode));
    mock().expectOneCall("mkdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mkdir, path, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mkdirat
TEST(EverySyscall, mkdirat) {
    mock_calls({"mkdirat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto mode = number<mode_t>(12);
    mock().expectOneCall("mkdirat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mkdirat, dirfd, path, mode));
    mock().expectOneCall("mkdirat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mkdirat, dirfd, path, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mknod
TEST(EverySyscall, mknod) {
    mock_calls({"mknod"});
    const char* const path = "the path";
    const auto mode = number<mode_t>(11);
    const auto dev = number<dev_t>(12);
    mock().expectOneCall("mknod")
        .withParameter("path", path)
        .withParameter("mode", expected(mode))
        .withParameter("dev", expected(dev))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mknod, path, mode, dev));
    mock().expectOneCall("mknod").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mknod, path, mode, dev));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mknodat
TEST(EverySyscall, mknodat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_mknodat, dirfd, path, mode, dev));
    mock().expectOneCall("mknodat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mknodat, dirfd, path, mode, dev));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mlock
TEST(EverySyscall, mlock) {
    mock_calls({"mlock"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    mock().expectOneCall("mlock")
        .withParameter("addr", static_cast<const void*>(addr.place()))
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mlock, addr.as<const void *>(), size));
    mock().expectOneCall("mlock").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mlock, addr.as<const void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mlock2
TEST(EverySyscall, mlock2) {
    mock_calls({"mlock2"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("mlock2")
        .withParameter("addr", static_cast<const void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mlock2, addr.as<const void *>(), size, flags));
    mock().expectOneCall("mlock2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mlock2, addr.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mlockall
TEST(EverySyscall, mlockall) {
    mock_calls({"mlockall"});
    const auto flags = number<int>(10);
    mock().expectOneCall("mlockall")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mlockall, flags));
    mock().expectOneCall("mlockall").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mlockall, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mmap
TEST(EverySyscall, mmap) {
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
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mmap, addr.as<void *>(), length, prot, flags, fd, offset));
    mock().expectOneCall("mmap").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mmap, addr.as<void *>(), length, prot, flags, fd, offset));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_modify_ldt
TEST(EverySyscall, modify_ldt) {
    mock_calls({"modify_ldt"});
    const auto func = number<int>(10);
    Sample ptr{11};
    const auto bytecount = number<unsigned long>(2);
    mock().expectOneCall("modify_ldt")
        .withParameter("func", expected(func))
        .withParameter("ptr", ptr.before(), bytecount)
        .withOutputParameterReturning("ptr", ptr.after(), Sample::size)
        .withParameter("bytecount", expected(bytecount))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_modify_ldt, func, ptr.as<void *>(), bytecount));
    ptr.check_written();
    mock().expectOneCall("modify_ldt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_modify_ldt, func, ptr.as<void *>(), bytecount));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mount
TEST(EverySyscall, mount) {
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
    LONGS_EQUAL(7, ::syscall(SYS_mount, source, target, filesystemtype, mountflags, data.as<const void *>()));
    mock().expectOneCall("mount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mount, source, target, filesystemtype, mountflags, data.as<const void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mount_setattr
TEST(EverySyscall, mount_setattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_mount_setattr, dirfd, path, flags, attr.as<struct mount_attr *>(), size));
    mock().expectOneCall("mount_setattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mount_setattr, dirfd, path, flags, attr.as<struct mount_attr *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_move_mount
TEST(EverySyscall, move_mount) {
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
    LONGS_EQUAL(7, ::syscall(SYS_move_mount, from_dirfd, from_path, to_dirfd, to_path, flags));
    mock().expectOneCall("move_mount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_move_mount, from_dirfd, from_path, to_dirfd, to_path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_move_pages
TEST(EverySyscall, move_pages) {
    mock_calls({"move_pages"});
    const auto pid = number<int>(10);
    const auto count = number<unsigned long>(2);
    Sample pages{12};
    Sample nodes{13};
    Sample status{14};
    const auto flags = number<int>(15);
    mock().expectOneCall("move_pages")
        .withParameter("pid", expected(pid))
        .withParameter("count", expected(count))
        .withParameter("pages", pages.before(), static_cast<std::size_t>(count) * sizeof(std::remove_pointer_t<void **>))
        .withParameter("nodes", nodes.before(), static_cast<std::size_t>(count) * sizeof(std::remove_pointer_t<const int *>))
        .withOutputParameterReturning("status", status.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_move_pages, pid, count, pages.as<void **>(), nodes.as<const int *>(), status.as<int *>(), flags));
    status.check_written();
    mock().expectOneCall("move_pages").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_move_pages, pid, count, pages.as<void **>(), nodes.as<const int *>(), status.as<int *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mprotect
TEST(EverySyscall, mprotect) {
    mock_calls({"mprotect"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    const auto prot = number<int>(12);
    mock().expectOneCall("mprotect")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("size", expected(size))
        .withParameter("prot", expected(prot))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mprotect, addr.as<void *>(), size, prot));
    mock().expectOneCall("mprotect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mprotect, addr.as<void *>(), size, prot));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mq_getsetattr
TEST(EverySyscall, mq_getsetattr) {
    mock_calls({"mq_getsetattr"});
    const auto mqdes = number<mqd_t>(10);
    Sample newattr{11};
    Sample oldattr{12};
    mock().expectOneCall("mq_getsetattr")
        .withParameter("mqdes", expected(mqdes))
        .withParameter("newattr", newattr.before(), sizeof(std::remove_pointer_t<const struct mq_attr *>))
        .withOutputParameterReturning("oldattr", oldattr.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mq_getsetattr, mqdes, newattr.as<const struct mq_attr *>(), oldattr.as<struct mq_attr *>()));
    oldattr.check_written();
    mock().expectOneCall("mq_getsetattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mq_getsetattr, mqdes, newattr.as<const struct mq_attr *>(), oldattr.as<struct mq_attr *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mq_notify
TEST(EverySyscall, mq_notify) {
    mock_calls({"mq_notify"});
    const auto mqdes = number<mqd_t>(10);
    Sample sevp{11};
    mock().expectOneCall("mq_notify")
        .withParameter("mqdes", expected(mqdes))
        .withParameter("sevp", sevp.before(), sizeof(std::remove_pointer_t<const struct sigevent *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mq_notify, mqdes, sevp.as<const struct sigevent *>()));
    mock().expectOneCall("mq_notify").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mq_notify, mqdes, sevp.as<const struct sigevent *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mq_open
TEST(EverySyscall, mq_open) {
    mock_calls({"mq_open"});
    const char* const name = "the name";
    const auto oflag = number<int>(11);
    const auto mode = number<mode_t>(12);
    Sample attr{13};
    mock().expectOneCall("mq_open")
        .withParameter("name", name)
        .withParameter("oflag", expected(oflag))
        .withParameter("mode", expected(mode))
        .withParameter("attr", attr.before(), sizeof(std::remove_pointer_t<const struct mq_attr *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mq_open, name, oflag, mode, attr.as<const struct mq_attr *>()));
    mock().expectOneCall("mq_open").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mq_open, name, oflag, mode, attr.as<const struct mq_attr *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mq_timedreceive
TEST(EverySyscall, mq_timedreceive) {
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
    LONGS_EQUAL(7, ::syscall(SYS_mq_timedreceive, mqdes, msg_ptr.as<char *>(), msg_len, msg_prio.as<unsigned int *>(), abs_timeout.as<const struct timespec *>()));
    msg_ptr.check_written();
    msg_prio.check_written();
    mock().expectOneCall("mq_timedreceive").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mq_timedreceive, mqdes, msg_ptr.as<char *>(), msg_len, msg_prio.as<unsigned int *>(), abs_timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mq_timedsend
TEST(EverySyscall, mq_timedsend) {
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
    LONGS_EQUAL(7, ::syscall(SYS_mq_timedsend, mqdes, msg_ptr.as<const char *>(), msg_len, msg_prio, abs_timeout.as<const struct timespec *>()));
    mock().expectOneCall("mq_timedsend").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mq_timedsend, mqdes, msg_ptr.as<const char *>(), msg_len, msg_prio, abs_timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mq_unlink
TEST(EverySyscall, mq_unlink) {
    mock_calls({"mq_unlink"});
    const char* const name = "the name";
    mock().expectOneCall("mq_unlink")
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mq_unlink, name));
    mock().expectOneCall("mq_unlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mq_unlink, name));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mremap
TEST(EverySyscall, mremap) {
    mock_calls({"mremap"});
    Sample old_address{10};
    const auto old_size = number<size_t>(11);
    const auto new_size = number<size_t>(12);
    const auto flags = number<int>(13);
    Sample new_address{14};
    mock().expectOneCall("mremap")
        .withParameter("old_address", static_cast<void*>(old_address.place()))
        .withParameter("old_size", expected(old_size))
        .withParameter("new_size", expected(new_size))
        .withParameter("flags", expected(flags))
        .withParameter("new_address", static_cast<void*>(new_address.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mremap, old_address.as<void *>(), old_size, new_size, flags, new_address.as<void *>()));
    mock().expectOneCall("mremap").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mremap, old_address.as<void *>(), old_size, new_size, flags, new_address.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_mseal
TEST(EverySyscall, mseal) {
    mock_calls({"mseal"});
    Sample start{10};
    const auto len = number<size_t>(11);
    const auto flags = number<unsigned long>(12);
    mock().expectOneCall("mseal")
        .withParameter("start", static_cast<void*>(start.place()))
        .withParameter("len", expected(len))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_mseal, start.as<void *>(), len, flags));
    mock().expectOneCall("mseal").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_mseal, start.as<void *>(), len, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_msgctl
TEST(EverySyscall, msgctl) {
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
    LONGS_EQUAL(7, ::syscall(SYS_msgctl, msqid, op, buf.as<struct msqid_ds *>()));
    buf.check_written();
    mock().expectOneCall("msgctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_msgctl, msqid, op, buf.as<struct msqid_ds *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_msgget
TEST(EverySyscall, msgget) {
    mock_calls({"msgget"});
    const auto key = number<key_t>(10);
    const auto msgflg = number<int>(11);
    mock().expectOneCall("msgget")
        .withParameter("key", expected(key))
        .withParameter("msgflg", expected(msgflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_msgget, key, msgflg));
    mock().expectOneCall("msgget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_msgget, key, msgflg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_msgrcv
TEST(EverySyscall, msgrcv) {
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
    LONGS_EQUAL(7, ::syscall(SYS_msgrcv, msqid, msgp.as<void *>(), msgsz, msgtyp, msgflg));
    msgp.check_written();
    mock().expectOneCall("msgrcv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_msgrcv, msqid, msgp.as<void *>(), msgsz, msgtyp, msgflg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_msgsnd
TEST(EverySyscall, msgsnd) {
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
    LONGS_EQUAL(7, ::syscall(SYS_msgsnd, msqid, msgp.as<const void *>(), msgsz, msgflg));
    mock().expectOneCall("msgsnd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_msgsnd, msqid, msgp.as<const void *>(), msgsz, msgflg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_msync
TEST(EverySyscall, msync) {
    mock_calls({"msync"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    const auto flags = number<int>(12);
    mock().expectOneCall("msync")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_msync, addr.as<void *>(), length, flags));
    mock().expectOneCall("msync").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_msync, addr.as<void *>(), length, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_munlock
TEST(EverySyscall, munlock) {
    mock_calls({"munlock"});
    Sample addr{10};
    const auto size = number<size_t>(11);
    mock().expectOneCall("munlock")
        .withParameter("addr", static_cast<const void*>(addr.place()))
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_munlock, addr.as<const void *>(), size));
    mock().expectOneCall("munlock").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_munlock, addr.as<const void *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_munlockall
TEST(EverySyscall, munlockall) {
    mock_calls({"munlockall"});
    mock().expectOneCall("munlockall")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_munlockall));
    mock().expectOneCall("munlockall").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_munlockall));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_munmap
TEST(EverySyscall, munmap) {
    mock_calls({"munmap"});
    Sample addr{10};
    const auto length = number<size_t>(11);
    mock().expectOneCall("munmap")
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("length", expected(length))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_munmap, addr.as<void *>(), length));
    mock().expectOneCall("munmap").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_munmap, addr.as<void *>(), length));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_name_to_handle_at
TEST(EverySyscall, name_to_handle_at) {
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
    LONGS_EQUAL(7, ::syscall(SYS_name_to_handle_at, dirfd, path, handle.as<struct file_handle *>(), mount_id.as<int *>(), flags));
    handle.check_written();
    mount_id.check_written();
    mock().expectOneCall("name_to_handle_at").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_name_to_handle_at, dirfd, path, handle.as<struct file_handle *>(), mount_id.as<int *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_nanosleep
TEST(EverySyscall, nanosleep) {
    mock_calls({"nanosleep"});
    Sample duration{10};
    Sample rem{11};
    mock().expectOneCall("nanosleep")
        .withParameter("duration", duration.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withOutputParameterReturning("rem", rem.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_nanosleep, duration.as<const struct timespec *>(), rem.as<struct timespec *>()));
    rem.check_written();
    mock().expectOneCall("nanosleep").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_nanosleep, duration.as<const struct timespec *>(), rem.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_newfstatat
TEST(EverySyscall, newfstatat) {
    mock_calls({"newfstatat"});
    const auto dfd = number<int>(10);
    const char* const filename = "the filename";
    Sample statbuf{12};
    const auto flag = number<int>(13);
    mock().expectOneCall("newfstatat")
        .withParameter("dfd", expected(dfd))
        .withParameter("filename", filename)
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .withParameter("flag", expected(flag))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_newfstatat, dfd, filename, statbuf.as<struct stat *>(), flag));
    statbuf.check_written();
    mock().expectOneCall("newfstatat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_newfstatat, dfd, filename, statbuf.as<struct stat *>(), flag));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_open
TEST(EverySyscall, open) {
    mock_calls({"open"});
    const char* const path = "the path";
    const auto flags = number<int>(11);
    const auto mode = number<mode_t>(12);
    mock().expectOneCall("open")
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_open, path, flags, mode));
    mock().expectOneCall("open").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_open, path, flags, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_open_by_handle_at
TEST(EverySyscall, open_by_handle_at) {
    mock_calls({"open_by_handle_at"});
    const auto mount_fd = number<int>(10);
    Sample handle{11};
    const auto flags = number<int>(12);
    mock().expectOneCall("open_by_handle_at")
        .withParameter("mount_fd", expected(mount_fd))
        .withParameter("handle", handle.before(), sizeof(std::remove_pointer_t<struct file_handle *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_open_by_handle_at, mount_fd, handle.as<struct file_handle *>(), flags));
    mock().expectOneCall("open_by_handle_at").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_open_by_handle_at, mount_fd, handle.as<struct file_handle *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_open_tree
TEST(EverySyscall, open_tree) {
    mock_calls({"open_tree"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("open_tree")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_open_tree, dirfd, path, flags));
    mock().expectOneCall("open_tree").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_open_tree, dirfd, path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_open_tree_attr
TEST(EverySyscall, open_tree_attr) {
    mock_calls({"open_tree_attr"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<unsigned int>(12);
    Sample attr{13};
    const auto size = number<size_t>(2);
    mock().expectOneCall("open_tree_attr")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .withParameter("attr", attr.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_open_tree_attr, dirfd, path, flags, attr.as<struct mount_attr *>(), size));
    mock().expectOneCall("open_tree_attr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_open_tree_attr, dirfd, path, flags, attr.as<struct mount_attr *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_openat
TEST(EverySyscall, openat) {
    mock_calls({"openat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<int>(12);
    const auto mode = number<mode_t>(13);
    mock().expectOneCall("openat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .withParameter("mode", expected(mode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_openat, dirfd, path, flags, mode));
    mock().expectOneCall("openat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_openat, dirfd, path, flags, mode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_openat2
TEST(EverySyscall, openat2) {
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
    LONGS_EQUAL(7, ::syscall(SYS_openat2, dirfd, path, how.as<struct open_how *>(), size));
    mock().expectOneCall("openat2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_openat2, dirfd, path, how.as<struct open_how *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pause
TEST(EverySyscall, pause) {
    mock_calls({"pause"});
    mock().expectOneCall("pause")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pause));
    mock().expectOneCall("pause").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pause));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_perf_event_open
TEST(EverySyscall, perf_event_open) {
    mock_calls({"perf_event_open"});
    Sample attr{10};
    const auto pid = number<pid_t>(11);
    const auto cpu = number<int>(12);
    const auto group_fd = number<int>(13);
    const auto flags = number<unsigned long>(14);
    mock().expectOneCall("perf_event_open")
        .withParameter("attr", attr.before(), sizeof(std::remove_pointer_t<struct perf_event_attr *>))
        .withParameter("pid", expected(pid))
        .withParameter("cpu", expected(cpu))
        .withParameter("group_fd", expected(group_fd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_perf_event_open, attr.as<struct perf_event_attr *>(), pid, cpu, group_fd, flags));
    mock().expectOneCall("perf_event_open").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_perf_event_open, attr.as<struct perf_event_attr *>(), pid, cpu, group_fd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_personality
TEST(EverySyscall, personality) {
    mock_calls({"personality"});
    const auto persona = number<unsigned long>(10);
    mock().expectOneCall("personality")
        .withParameter("persona", expected(persona))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_personality, persona));
    mock().expectOneCall("personality").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_personality, persona));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pidfd_getfd
TEST(EverySyscall, pidfd_getfd) {
    mock_calls({"pidfd_getfd"});
    const auto pidfd = number<int>(10);
    const auto targetfd = number<int>(11);
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("pidfd_getfd")
        .withParameter("pidfd", expected(pidfd))
        .withParameter("targetfd", expected(targetfd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pidfd_getfd, pidfd, targetfd, flags));
    mock().expectOneCall("pidfd_getfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pidfd_getfd, pidfd, targetfd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pidfd_open
TEST(EverySyscall, pidfd_open) {
    mock_calls({"pidfd_open"});
    const auto pid = number<pid_t>(10);
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("pidfd_open")
        .withParameter("pid", expected(pid))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pidfd_open, pid, flags));
    mock().expectOneCall("pidfd_open").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pidfd_open, pid, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pidfd_send_signal
TEST(EverySyscall, pidfd_send_signal) {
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
    LONGS_EQUAL(7, ::syscall(SYS_pidfd_send_signal, pidfd, sig, info.as<siginfo_t *>(), flags));
    mock().expectOneCall("pidfd_send_signal").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pidfd_send_signal, pidfd, sig, info.as<siginfo_t *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pipe
TEST(EverySyscall, pipe) {
    mock_calls({"pipe"});
    Sample pipefd{10};
    mock().expectOneCall("pipe")
        .withOutputParameterReturning("pipefd", pipefd.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pipe, pipefd.as<int *>()));
    pipefd.check_written();
    mock().expectOneCall("pipe").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pipe, pipefd.as<int *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pipe2
TEST(EverySyscall, pipe2) {
    mock_calls({"pipe2"});
    Sample pipefd{10};
    const auto flags = number<int>(11);
    mock().expectOneCall("pipe2")
        .withOutputParameterReturning("pipefd", pipefd.after(), Sample::size)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pipe2, pipefd.as<int *>(), flags));
    pipefd.check_written();
    mock().expectOneCall("pipe2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pipe2, pipefd.as<int *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pivot_root
TEST(EverySyscall, pivot_root) {
    mock_calls({"pivot_root"});
    const char* const new_root = "the new_root";
    const char* const put_old = "the put_old";
    mock().expectOneCall("pivot_root")
        .withParameter("new_root", new_root)
        .withParameter("put_old", put_old)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pivot_root, new_root, put_old));
    mock().expectOneCall("pivot_root").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pivot_root, new_root, put_old));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pkey_alloc
TEST(EverySyscall, pkey_alloc) {
    mock_calls({"pkey_alloc"});
    const auto flags = number<unsigned int>(10);
    const auto access_rights = number<unsigned int>(11);
    mock().expectOneCall("pkey_alloc")
        .withParameter("flags", expected(flags))
        .withParameter("access_rights", expected(access_rights))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pkey_alloc, flags, access_rights));
    mock().expectOneCall("pkey_alloc").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pkey_alloc, flags, access_rights));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pkey_free
TEST(EverySyscall, pkey_free) {
    mock_calls({"pkey_free"});
    const auto pkey = number<int>(10);
    mock().expectOneCall("pkey_free")
        .withParameter("pkey", expected(pkey))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pkey_free, pkey));
    mock().expectOneCall("pkey_free").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pkey_free, pkey));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pkey_mprotect
TEST(EverySyscall, pkey_mprotect) {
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
    LONGS_EQUAL(7, ::syscall(SYS_pkey_mprotect, addr.as<void *>(), size, prot, pkey));
    mock().expectOneCall("pkey_mprotect").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pkey_mprotect, addr.as<void *>(), size, prot, pkey));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_poll
TEST(EverySyscall, poll) {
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
    LONGS_EQUAL(7, ::syscall(SYS_poll, fds.as<struct pollfd *>(), nfds, timeout));
    fds.check_written();
    mock().expectOneCall("poll").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_poll, fds.as<struct pollfd *>(), nfds, timeout));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ppoll
TEST(EverySyscall, ppoll) {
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
    LONGS_EQUAL(7, ::syscall(SYS_ppoll, fds.as<struct pollfd *>(), nfds, tmo_p.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    fds.check_written();
    mock().expectOneCall("ppoll").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ppoll, fds.as<struct pollfd *>(), nfds, tmo_p.as<const struct timespec *>(), sigmask.as<const sigset_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_prctl
TEST(EverySyscall, prctl) {
    mock_calls({"prctl"});
    const auto op = number<int>(10);
    const auto arg2 = number<unsigned long>(11);
    const auto arg3 = number<unsigned long>(12);
    const auto arg4 = number<unsigned long>(13);
    const auto arg5 = number<unsigned long>(14);
    mock().expectOneCall("prctl")
        .withParameter("op", expected(op))
        .withParameter("arg2", expected(arg2))
        .withParameter("arg3", expected(arg3))
        .withParameter("arg4", expected(arg4))
        .withParameter("arg5", expected(arg5))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_prctl, op, arg2, arg3, arg4, arg5));
    mock().expectOneCall("prctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_prctl, op, arg2, arg3, arg4, arg5));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pread64
TEST(EverySyscall, pread64) {
    mock_calls({"pread64"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    const auto pos = number<off_t>(13);
    mock().expectOneCall("pread64")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("count", expected(count))
        .withParameter("pos", expected(pos))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pread64, fd, buf.as<void *>(), count, pos));
    buf.check_written();
    mock().expectOneCall("pread64").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pread64, fd, buf.as<void *>(), count, pos));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_preadv
TEST(EverySyscall, preadv) {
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
    LONGS_EQUAL(7, ::syscall(SYS_preadv, fd, iov.as<const struct iovec *>(), iovcnt, offset));
    mock().expectOneCall("preadv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_preadv, fd, iov.as<const struct iovec *>(), iovcnt, offset));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_preadv2
TEST(EverySyscall, preadv2) {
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
    LONGS_EQUAL(7, ::syscall(SYS_preadv2, fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    mock().expectOneCall("preadv2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_preadv2, fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_prlimit64
TEST(EverySyscall, prlimit64) {
    mock_calls({"prlimit64"});
    const auto pid = number<pid_t>(10);
    const auto resource = number<unsigned int>(11);
    Sample new_rlim{12};
    Sample old_rlim{13};
    mock().expectOneCall("prlimit64")
        .withParameter("pid", expected(pid))
        .withParameter("resource", expected(resource))
        .withParameter("new_rlim", new_rlim.before(), sizeof(std::remove_pointer_t<const struct rlimit *>))
        .withOutputParameterReturning("old_rlim", old_rlim.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_prlimit64, pid, resource, new_rlim.as<const struct rlimit *>(), old_rlim.as<struct rlimit *>()));
    old_rlim.check_written();
    mock().expectOneCall("prlimit64").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_prlimit64, pid, resource, new_rlim.as<const struct rlimit *>(), old_rlim.as<struct rlimit *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_process_madvise
TEST(EverySyscall, process_madvise) {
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
    LONGS_EQUAL(7, ::syscall(SYS_process_madvise, pidfd, iovec.as<const struct iovec *>(), n, advice, flags));
    mock().expectOneCall("process_madvise").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_process_madvise, pidfd, iovec.as<const struct iovec *>(), n, advice, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_process_mrelease
TEST(EverySyscall, process_mrelease) {
    mock_calls({"process_mrelease"});
    const auto pidfd = number<int>(10);
    const auto flags = number<unsigned int>(11);
    mock().expectOneCall("process_mrelease")
        .withParameter("pidfd", expected(pidfd))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_process_mrelease, pidfd, flags));
    mock().expectOneCall("process_mrelease").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_process_mrelease, pidfd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_process_vm_readv
TEST(EverySyscall, process_vm_readv) {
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
    LONGS_EQUAL(7, ::syscall(SYS_process_vm_readv, pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    mock().expectOneCall("process_vm_readv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_process_vm_readv, pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_process_vm_writev
TEST(EverySyscall, process_vm_writev) {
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
    LONGS_EQUAL(7, ::syscall(SYS_process_vm_writev, pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    mock().expectOneCall("process_vm_writev").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_process_vm_writev, pid, local_iov.as<const struct iovec *>(), liovcnt, remote_iov.as<const struct iovec *>(), riovcnt, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pselect6
TEST(EverySyscall, pselect6) {
    mock_calls({"pselect6"});
    const auto n = number<int>(10);
    Sample inp{11};
    Sample outp{12};
    Sample exp{13};
    Sample tsp{14};
    Sample sig{15};
    mock().expectOneCall("pselect6")
        .withParameter("n", expected(n))
        .withParameter("inp", inp.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("inp", inp.after(), Sample::size)
        .withParameter("outp", outp.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("outp", outp.after(), Sample::size)
        .withParameter("exp", exp.before(), sizeof(std::remove_pointer_t<fd_set *>))
        .withOutputParameterReturning("exp", exp.after(), Sample::size)
        .withParameter("tsp", tsp.before(), sizeof(std::remove_pointer_t<struct timespec *>))
        .withOutputParameterReturning("tsp", tsp.after(), Sample::size)
        .withParameter("sig", static_cast<void*>(sig.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pselect6, n, inp.as<fd_set *>(), outp.as<fd_set *>(), exp.as<fd_set *>(), tsp.as<struct timespec *>(), sig.as<void *>()));
    inp.check_written();
    outp.check_written();
    exp.check_written();
    tsp.check_written();
    mock().expectOneCall("pselect6").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pselect6, n, inp.as<fd_set *>(), outp.as<fd_set *>(), exp.as<fd_set *>(), tsp.as<struct timespec *>(), sig.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ptrace
TEST(EverySyscall, ptrace) {
    mock_calls({"ptrace"});
    const auto op = number<long>(10);
    const auto pid = number<pid_t>(11);
    Sample addr{12};
    Sample data{13};
    mock().expectOneCall("ptrace")
        .withParameter("op", expected(op))
        .withParameter("pid", expected(pid))
        .withParameter("addr", static_cast<void*>(addr.place()))
        .withParameter("data", static_cast<void*>(data.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ptrace, op, pid, addr.as<void *>(), data.as<void *>()));
    mock().expectOneCall("ptrace").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ptrace, op, pid, addr.as<void *>(), data.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pwrite64
TEST(EverySyscall, pwrite64) {
    mock_calls({"pwrite64"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    const auto pos = number<off_t>(13);
    mock().expectOneCall("pwrite64")
        .withParameter("fd", expected(fd))
        .withParameter("buf", buf.before(), count)
        .withParameter("count", expected(count))
        .withParameter("pos", expected(pos))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_pwrite64, fd, buf.as<const void *>(), count, pos));
    mock().expectOneCall("pwrite64").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pwrite64, fd, buf.as<const void *>(), count, pos));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pwritev
TEST(EverySyscall, pwritev) {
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
    LONGS_EQUAL(7, ::syscall(SYS_pwritev, fd, iov.as<const struct iovec *>(), iovcnt, offset));
    mock().expectOneCall("pwritev").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pwritev, fd, iov.as<const struct iovec *>(), iovcnt, offset));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_pwritev2
TEST(EverySyscall, pwritev2) {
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
    LONGS_EQUAL(7, ::syscall(SYS_pwritev2, fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    mock().expectOneCall("pwritev2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_pwritev2, fd, iov.as<const struct iovec *>(), iovcnt, offset, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_quotactl
TEST(EverySyscall, quotactl) {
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
    LONGS_EQUAL(7, ::syscall(SYS_quotactl, op, special, id, addr.as<caddr_t>()));
    mock().expectOneCall("quotactl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_quotactl, op, special, id, addr.as<caddr_t>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_quotactl_fd
TEST(EverySyscall, quotactl_fd) {
    mock_calls({"quotactl_fd"});
    const auto fd = number<int>(10);
    const auto op = number<int>(11);
    const auto id = number<int>(12);
    Sample addr{13};
    mock().expectOneCall("quotactl_fd")
        .withParameter("fd", expected(fd))
        .withParameter("op", expected(op))
        .withParameter("id", expected(id))
        .withParameter("addr", static_cast<void*>(addr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_quotactl_fd, fd, op, id, addr.as<caddr_t>()));
    mock().expectOneCall("quotactl_fd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_quotactl_fd, fd, op, id, addr.as<caddr_t>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_read
TEST(EverySyscall, read) {
    mock_calls({"read"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    mock().expectOneCall("read")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_read, fd, buf.as<void *>(), count));
    buf.check_written();
    mock().expectOneCall("read").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_read, fd, buf.as<void *>(), count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_readahead
TEST(EverySyscall, readahead) {
    mock_calls({"readahead"});
    const auto fd = number<int>(10);
    const auto offset = number<off_t>(11);
    const auto count = number<size_t>(12);
    mock().expectOneCall("readahead")
        .withParameter("fd", expected(fd))
        .withParameter("offset", expected(offset))
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_readahead, fd, offset, count));
    mock().expectOneCall("readahead").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_readahead, fd, offset, count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_readlink
TEST(EverySyscall, readlink) {
    mock_calls({"readlink"});
    const char* const path = "the path";
    Sample buf{11};
    const auto bufsiz = number<size_t>(2);
    mock().expectOneCall("readlink")
        .withParameter("path", path)
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .withParameter("bufsiz", expected(bufsiz))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_readlink, path, buf.as<char *>(), bufsiz));
    buf.check_written();
    mock().expectOneCall("readlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_readlink, path, buf.as<char *>(), bufsiz));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_readlinkat
TEST(EverySyscall, readlinkat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_readlinkat, dirfd, path, buf.as<char *>(), bufsiz));
    buf.check_written();
    mock().expectOneCall("readlinkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_readlinkat, dirfd, path, buf.as<char *>(), bufsiz));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_readv
TEST(EverySyscall, readv) {
    mock_calls({"readv"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    mock().expectOneCall("readv")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_readv, fd, iov.as<const struct iovec *>(), iovcnt));
    mock().expectOneCall("readv").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_readv, fd, iov.as<const struct iovec *>(), iovcnt));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_reboot
TEST(EverySyscall, reboot) {
    mock_calls({"reboot"});
    const auto magic = number<int>(10);
    const auto magic2 = number<int>(11);
    const auto op = number<int>(12);
    Sample arg{13};
    mock().expectOneCall("reboot")
        .withParameter("magic", expected(magic))
        .withParameter("magic2", expected(magic2))
        .withParameter("op", expected(op))
        .withParameter("arg", static_cast<void*>(arg.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_reboot, magic, magic2, op, arg.as<void *>()));
    mock().expectOneCall("reboot").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_reboot, magic, magic2, op, arg.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_recvfrom
TEST(EverySyscall, recvfrom) {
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
    LONGS_EQUAL(7, ::syscall(SYS_recvfrom, sockfd, buf.as<void *>(), size, flags, src_addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    buf.check_written();
    src_addr.check_written();
    addrlen.check_written();
    mock().expectOneCall("recvfrom").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_recvfrom, sockfd, buf.as<void *>(), size, flags, src_addr.as<struct sockaddr *>(), addrlen.as<socklen_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_recvmmsg
TEST(EverySyscall, recvmmsg) {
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
    LONGS_EQUAL(7, ::syscall(SYS_recvmmsg, sockfd, msgvec.as<struct mmsghdr *>(), n, flags, timeout.as<struct timespec *>()));
    msgvec.check_written();
    timeout.check_written();
    mock().expectOneCall("recvmmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_recvmmsg, sockfd, msgvec.as<struct mmsghdr *>(), n, flags, timeout.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_recvmsg
TEST(EverySyscall, recvmsg) {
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
    LONGS_EQUAL(7, ::syscall(SYS_recvmsg, sockfd, msg.as<struct msghdr *>(), flags));
    msg.check_written();
    mock().expectOneCall("recvmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_recvmsg, sockfd, msg.as<struct msghdr *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_remap_file_pages
TEST(EverySyscall, remap_file_pages) {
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
    LONGS_EQUAL(7, ::syscall(SYS_remap_file_pages, addr.as<void *>(), size, prot, pgoff, flags));
    mock().expectOneCall("remap_file_pages").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_remap_file_pages, addr.as<void *>(), size, prot, pgoff, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_removexattr
TEST(EverySyscall, removexattr) {
    mock_calls({"removexattr"});
    const char* const path = "the path";
    const char* const name = "the name";
    mock().expectOneCall("removexattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_removexattr, path, name));
    mock().expectOneCall("removexattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_removexattr, path, name));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_removexattrat
TEST(EverySyscall, removexattrat) {
    mock_calls({"removexattrat"});
    const auto dfd = number<int>(10);
    const char* const pathname = "the pathname";
    const auto at_flags = number<unsigned int>(12);
    const char* const name = "the name";
    mock().expectOneCall("removexattrat")
        .withParameter("dfd", expected(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", expected(at_flags))
        .withParameter("name", name)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_removexattrat, dfd, pathname, at_flags, name));
    mock().expectOneCall("removexattrat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_removexattrat, dfd, pathname, at_flags, name));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rename
TEST(EverySyscall, rename) {
    mock_calls({"rename"});
    const char* const oldpath = "the oldpath";
    const char* const newpath = "the newpath";
    mock().expectOneCall("rename")
        .withParameter("oldpath", oldpath)
        .withParameter("newpath", newpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rename, oldpath, newpath));
    mock().expectOneCall("rename").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rename, oldpath, newpath));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_renameat
TEST(EverySyscall, renameat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_renameat, olddirfd, oldpath, newdirfd, newpath));
    mock().expectOneCall("renameat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_renameat, olddirfd, oldpath, newdirfd, newpath));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_renameat2
TEST(EverySyscall, renameat2) {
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
    LONGS_EQUAL(7, ::syscall(SYS_renameat2, olddirfd, oldpath, newdirfd, newpath, flags));
    mock().expectOneCall("renameat2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_renameat2, olddirfd, oldpath, newdirfd, newpath, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_request_key
TEST(EverySyscall, request_key) {
    mock_calls({"request_key"});
    const char* const type = "the type";
    const char* const description = "the description";
    const char* const callout_info = "the callout_info";
    const auto dest_keyring = number<key_serial_t>(13);
    mock().expectOneCall("request_key")
        .withParameter("type", type)
        .withParameter("description", description)
        .withParameter("callout_info", callout_info)
        .withParameter("dest_keyring", expected(dest_keyring))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_request_key, type, description, callout_info, dest_keyring));
    mock().expectOneCall("request_key").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_request_key, type, description, callout_info, dest_keyring));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_restart_syscall
TEST(EverySyscall, restart_syscall) {
    mock_calls({"restart_syscall"});
    mock().expectOneCall("restart_syscall")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_restart_syscall));
    mock().expectOneCall("restart_syscall").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_restart_syscall));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rmdir
TEST(EverySyscall, rmdir) {
    mock_calls({"rmdir"});
    const char* const path = "the path";
    mock().expectOneCall("rmdir")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rmdir, path));
    mock().expectOneCall("rmdir").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rmdir, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rseq
TEST(EverySyscall, rseq) {
    mock_calls({"rseq"});
    Sample rseq{10};
    const auto rseq_len = number<uint32_t>(11);
    const auto flags = number<int>(12);
    const auto sig = number<uint32_t>(13);
    mock().expectOneCall("rseq")
        .withParameter("rseq", static_cast<void*>(rseq.place()))
        .withParameter("rseq_len", expected(rseq_len))
        .withParameter("flags", expected(flags))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rseq, rseq.as<struct rseq *>(), rseq_len, flags, sig));
    mock().expectOneCall("rseq").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rseq, rseq.as<struct rseq *>(), rseq_len, flags, sig));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_sigaction
TEST(EverySyscall, rt_sigaction) {
    mock_calls({"rt_sigaction"});
    const auto sig = number<int>(10);
    Sample act{11};
    Sample oact{12};
    const auto sigsetsize = number<size_t>(13);
    mock().expectOneCall("rt_sigaction")
        .withParameter("sig", expected(sig))
        .withParameter("act", act.before(), sizeof(std::remove_pointer_t<const struct sigaction *>))
        .withOutputParameterReturning("oact", oact.after(), Sample::size)
        .withParameter("sigsetsize", expected(sigsetsize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_sigaction, sig, act.as<const struct sigaction *>(), oact.as<struct sigaction *>(), sigsetsize));
    oact.check_written();
    mock().expectOneCall("rt_sigaction").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_sigaction, sig, act.as<const struct sigaction *>(), oact.as<struct sigaction *>(), sigsetsize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_sigpending
TEST(EverySyscall, rt_sigpending) {
    mock_calls({"rt_sigpending"});
    Sample uset{10};
    const auto sigsetsize = number<size_t>(11);
    mock().expectOneCall("rt_sigpending")
        .withOutputParameterReturning("uset", uset.after(), Sample::size)
        .withParameter("sigsetsize", expected(sigsetsize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_sigpending, uset.as<sigset_t *>(), sigsetsize));
    uset.check_written();
    mock().expectOneCall("rt_sigpending").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_sigpending, uset.as<sigset_t *>(), sigsetsize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_sigprocmask
TEST(EverySyscall, rt_sigprocmask) {
    mock_calls({"rt_sigprocmask"});
    const auto how = number<int>(10);
    Sample set{11};
    Sample oldset{12};
    const auto sigsetsize = number<size_t>(13);
    mock().expectOneCall("rt_sigprocmask")
        .withParameter("how", expected(how))
        .withParameter("set", set.before(), _NSIG / 8)
        .withOutputParameterReturning("oldset", oldset.after(), Sample::size)
        .withParameter("sigsetsize", expected(sigsetsize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_sigprocmask, how, set.as<const sigset_t *>(), oldset.as<sigset_t *>(), sigsetsize));
    oldset.check_written();
    mock().expectOneCall("rt_sigprocmask").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_sigprocmask, how, set.as<const sigset_t *>(), oldset.as<sigset_t *>(), sigsetsize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_sigqueueinfo
TEST(EverySyscall, rt_sigqueueinfo) {
    mock_calls({"rt_sigqueueinfo"});
    const auto tgid = number<pid_t>(10);
    const auto sig = number<int>(11);
    Sample info{12};
    mock().expectOneCall("rt_sigqueueinfo")
        .withParameter("tgid", expected(tgid))
        .withParameter("sig", expected(sig))
        .withParameter("info", info.before(), sizeof(std::remove_pointer_t<siginfo_t *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_sigqueueinfo, tgid, sig, info.as<siginfo_t *>()));
    mock().expectOneCall("rt_sigqueueinfo").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_sigqueueinfo, tgid, sig, info.as<siginfo_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_sigsuspend
TEST(EverySyscall, rt_sigsuspend) {
    mock_calls({"rt_sigsuspend"});
    Sample unewset{10};
    const auto sigsetsize = number<size_t>(11);
    mock().expectOneCall("rt_sigsuspend")
        .withParameter("unewset", unewset.before(), _NSIG / 8)
        .withParameter("sigsetsize", expected(sigsetsize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_sigsuspend, unewset.as<const sigset_t *>(), sigsetsize));
    mock().expectOneCall("rt_sigsuspend").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_sigsuspend, unewset.as<const sigset_t *>(), sigsetsize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_sigtimedwait
TEST(EverySyscall, rt_sigtimedwait) {
    mock_calls({"rt_sigtimedwait"});
    Sample uthese{10};
    Sample uinfo{11};
    Sample uts{12};
    const auto sigsetsize = number<size_t>(13);
    mock().expectOneCall("rt_sigtimedwait")
        .withParameter("uthese", uthese.before(), _NSIG / 8)
        .withOutputParameterReturning("uinfo", uinfo.after(), Sample::size)
        .withParameter("uts", uts.before(), sizeof(std::remove_pointer_t<const struct timespec *>))
        .withParameter("sigsetsize", expected(sigsetsize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_sigtimedwait, uthese.as<const sigset_t *>(), uinfo.as<siginfo_t *>(), uts.as<const struct timespec *>(), sigsetsize));
    uinfo.check_written();
    mock().expectOneCall("rt_sigtimedwait").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_sigtimedwait, uthese.as<const sigset_t *>(), uinfo.as<siginfo_t *>(), uts.as<const struct timespec *>(), sigsetsize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_rt_tgsigqueueinfo
TEST(EverySyscall, rt_tgsigqueueinfo) {
    mock_calls({"rt_tgsigqueueinfo"});
    const auto tgid = number<pid_t>(10);
    const auto tid = number<pid_t>(11);
    const auto sig = number<int>(12);
    Sample info{13};
    mock().expectOneCall("rt_tgsigqueueinfo")
        .withParameter("tgid", expected(tgid))
        .withParameter("tid", expected(tid))
        .withParameter("sig", expected(sig))
        .withParameter("info", info.before(), sizeof(std::remove_pointer_t<siginfo_t *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_rt_tgsigqueueinfo, tgid, tid, sig, info.as<siginfo_t *>()));
    mock().expectOneCall("rt_tgsigqueueinfo").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_rt_tgsigqueueinfo, tgid, tid, sig, info.as<siginfo_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_get_priority_max
TEST(EverySyscall, sched_get_priority_max) {
    mock_calls({"sched_get_priority_max"});
    const auto policy = number<int>(10);
    mock().expectOneCall("sched_get_priority_max")
        .withParameter("policy", expected(policy))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_get_priority_max, policy));
    mock().expectOneCall("sched_get_priority_max").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_get_priority_max, policy));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_get_priority_min
TEST(EverySyscall, sched_get_priority_min) {
    mock_calls({"sched_get_priority_min"});
    const auto policy = number<int>(10);
    mock().expectOneCall("sched_get_priority_min")
        .withParameter("policy", expected(policy))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_get_priority_min, policy));
    mock().expectOneCall("sched_get_priority_min").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_get_priority_min, policy));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_getaffinity
TEST(EverySyscall, sched_getaffinity) {
    mock_calls({"sched_getaffinity"});
    const auto pid = number<pid_t>(10);
    const auto cpusetsize = number<size_t>(11);
    Sample mask{12};
    mock().expectOneCall("sched_getaffinity")
        .withParameter("pid", expected(pid))
        .withParameter("cpusetsize", expected(cpusetsize))
        .withOutputParameterReturning("mask", mask.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_getaffinity, pid, cpusetsize, mask.as<cpu_set_t *>()));
    mask.check_written();
    mock().expectOneCall("sched_getaffinity").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_getaffinity, pid, cpusetsize, mask.as<cpu_set_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_getattr
TEST(EverySyscall, sched_getattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_sched_getattr, pid, attr.as<struct sched_attr *>(), size, flags));
    attr.check_written();
    mock().expectOneCall("sched_getattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_getattr, pid, attr.as<struct sched_attr *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_getparam
TEST(EverySyscall, sched_getparam) {
    mock_calls({"sched_getparam"});
    const auto pid = number<pid_t>(10);
    Sample param{11};
    mock().expectOneCall("sched_getparam")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("param", param.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_getparam, pid, param.as<struct sched_param *>()));
    param.check_written();
    mock().expectOneCall("sched_getparam").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_getparam, pid, param.as<struct sched_param *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_getscheduler
TEST(EverySyscall, sched_getscheduler) {
    mock_calls({"sched_getscheduler"});
    const auto pid = number<pid_t>(10);
    mock().expectOneCall("sched_getscheduler")
        .withParameter("pid", expected(pid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_getscheduler, pid));
    mock().expectOneCall("sched_getscheduler").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_getscheduler, pid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_rr_get_interval
TEST(EverySyscall, sched_rr_get_interval) {
    mock_calls({"sched_rr_get_interval"});
    const auto pid = number<pid_t>(10);
    Sample tp{11};
    mock().expectOneCall("sched_rr_get_interval")
        .withParameter("pid", expected(pid))
        .withOutputParameterReturning("tp", tp.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_rr_get_interval, pid, tp.as<struct timespec *>()));
    tp.check_written();
    mock().expectOneCall("sched_rr_get_interval").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_rr_get_interval, pid, tp.as<struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_setaffinity
TEST(EverySyscall, sched_setaffinity) {
    mock_calls({"sched_setaffinity"});
    const auto pid = number<pid_t>(10);
    const auto cpusetsize = number<size_t>(2);
    Sample mask{12};
    mock().expectOneCall("sched_setaffinity")
        .withParameter("pid", expected(pid))
        .withParameter("cpusetsize", expected(cpusetsize))
        .withParameter("mask", mask.before(), cpusetsize)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_setaffinity, pid, cpusetsize, mask.as<const cpu_set_t *>()));
    mock().expectOneCall("sched_setaffinity").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_setaffinity, pid, cpusetsize, mask.as<const cpu_set_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_setattr
TEST(EverySyscall, sched_setattr) {
    mock_calls({"sched_setattr"});
    const auto pid = number<pid_t>(10);
    Sample attr{11};
    const auto flags = number<unsigned int>(12);
    mock().expectOneCall("sched_setattr")
        .withParameter("pid", expected(pid))
        .withParameter("attr", attr.before(), attr.sized(24))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_setattr, pid, attr.as<struct sched_attr *>(), flags));
    mock().expectOneCall("sched_setattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_setattr, pid, attr.as<struct sched_attr *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_setparam
TEST(EverySyscall, sched_setparam) {
    mock_calls({"sched_setparam"});
    const auto pid = number<pid_t>(10);
    Sample param{11};
    mock().expectOneCall("sched_setparam")
        .withParameter("pid", expected(pid))
        .withParameter("param", param.before(), sizeof(std::remove_pointer_t<const struct sched_param *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_setparam, pid, param.as<const struct sched_param *>()));
    mock().expectOneCall("sched_setparam").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_setparam, pid, param.as<const struct sched_param *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_setscheduler
TEST(EverySyscall, sched_setscheduler) {
    mock_calls({"sched_setscheduler"});
    const auto pid = number<pid_t>(10);
    const auto policy = number<int>(11);
    Sample param{12};
    mock().expectOneCall("sched_setscheduler")
        .withParameter("pid", expected(pid))
        .withParameter("policy", expected(policy))
        .withParameter("param", param.before(), sizeof(std::remove_pointer_t<const struct sched_param *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_setscheduler, pid, policy, param.as<const struct sched_param *>()));
    mock().expectOneCall("sched_setscheduler").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_setscheduler, pid, policy, param.as<const struct sched_param *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sched_yield
TEST(EverySyscall, sched_yield) {
    mock_calls({"sched_yield"});
    mock().expectOneCall("sched_yield")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sched_yield));
    mock().expectOneCall("sched_yield").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sched_yield));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_seccomp
TEST(EverySyscall, seccomp) {
    mock_calls({"seccomp"});
    const auto operation = number<unsigned int>(10);
    const auto flags = number<unsigned int>(11);
    Sample args{12};
    mock().expectOneCall("seccomp")
        .withParameter("operation", expected(operation))
        .withParameter("flags", expected(flags))
        .withParameter("args", static_cast<void*>(args.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_seccomp, operation, flags, args.as<void *>()));
    mock().expectOneCall("seccomp").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_seccomp, operation, flags, args.as<void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_select
TEST(EverySyscall, select) {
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
    LONGS_EQUAL(7, ::syscall(SYS_select, nfds, readfds.as<fd_set *>(), writefds.as<fd_set *>(), exceptfds.as<fd_set *>(), timeout.as<struct timeval *>()));
    readfds.check_written();
    writefds.check_written();
    exceptfds.check_written();
    timeout.check_written();
    mock().expectOneCall("select").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_select, nfds, readfds.as<fd_set *>(), writefds.as<fd_set *>(), exceptfds.as<fd_set *>(), timeout.as<struct timeval *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_semctl
TEST(EverySyscall, semctl) {
    mock_calls({"semctl"});
    const auto semid = number<int>(10);
    const auto semnum = number<int>(11);
    const auto op = number<int>(12);
    const auto arg = number<unsigned long>(13);
    mock().expectOneCall("semctl")
        .withParameter("semid", expected(semid))
        .withParameter("semnum", expected(semnum))
        .withParameter("op", expected(op))
        .withParameter("arg", expected(arg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_semctl, semid, semnum, op, arg));
    mock().expectOneCall("semctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_semctl, semid, semnum, op, arg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_semget
TEST(EverySyscall, semget) {
    mock_calls({"semget"});
    const auto key = number<key_t>(10);
    const auto nsems = number<int>(11);
    const auto semflg = number<int>(12);
    mock().expectOneCall("semget")
        .withParameter("key", expected(key))
        .withParameter("nsems", expected(nsems))
        .withParameter("semflg", expected(semflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_semget, key, nsems, semflg));
    mock().expectOneCall("semget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_semget, key, nsems, semflg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_semop
TEST(EverySyscall, semop) {
    mock_calls({"semop"});
    const auto semid = number<int>(10);
    Sample sops{11};
    const auto nsops = number<size_t>(2);
    mock().expectOneCall("semop")
        .withParameter("semid", expected(semid))
        .withParameter("sops", sops.before(), static_cast<std::size_t>(nsops) * sizeof(std::remove_pointer_t<struct sembuf *>))
        .withParameter("nsops", expected(nsops))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_semop, semid, sops.as<struct sembuf *>(), nsops));
    mock().expectOneCall("semop").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_semop, semid, sops.as<struct sembuf *>(), nsops));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_semtimedop
TEST(EverySyscall, semtimedop) {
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
    LONGS_EQUAL(7, ::syscall(SYS_semtimedop, semid, sops.as<struct sembuf *>(), nsops, timeout.as<const struct timespec *>()));
    mock().expectOneCall("semtimedop").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_semtimedop, semid, sops.as<struct sembuf *>(), nsops, timeout.as<const struct timespec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sendfile
TEST(EverySyscall, sendfile) {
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
    LONGS_EQUAL(7, ::syscall(SYS_sendfile, out_fd, in_fd, offset.as<off_t *>(), count));
    offset.check_written();
    mock().expectOneCall("sendfile").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sendfile, out_fd, in_fd, offset.as<off_t *>(), count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sendmmsg
TEST(EverySyscall, sendmmsg) {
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
    LONGS_EQUAL(7, ::syscall(SYS_sendmmsg, sockfd, msgvec.as<struct mmsghdr *>(), n, flags));
    msgvec.check_written();
    mock().expectOneCall("sendmmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sendmmsg, sockfd, msgvec.as<struct mmsghdr *>(), n, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sendmsg
TEST(EverySyscall, sendmsg) {
    mock_calls({"sendmsg"});
    const auto sockfd = number<int>(10);
    Sample msg{11};
    const auto flags = number<int>(12);
    mock().expectOneCall("sendmsg")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("msg", msg.before(), sizeof(std::remove_pointer_t<const struct msghdr *>))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sendmsg, sockfd, msg.as<const struct msghdr *>(), flags));
    mock().expectOneCall("sendmsg").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sendmsg, sockfd, msg.as<const struct msghdr *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sendto
TEST(EverySyscall, sendto) {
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
    LONGS_EQUAL(7, ::syscall(SYS_sendto, sockfd, buf.as<const void *>(), size, flags, dest_addr.as<const struct sockaddr *>(), addrlen));
    mock().expectOneCall("sendto").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sendto, sockfd, buf.as<const void *>(), size, flags, dest_addr.as<const struct sockaddr *>(), addrlen));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_set_mempolicy
TEST(EverySyscall, set_mempolicy) {
    mock_calls({"set_mempolicy"});
    const auto mode = number<int>(10);
    Sample nodemask{11};
    const auto maxnode = number<unsigned long>(2);
    mock().expectOneCall("set_mempolicy")
        .withParameter("mode", expected(mode))
        .withParameter("nodemask", nodemask.before(), longs(maxnode) * sizeof(std::remove_pointer_t<const unsigned long *>))
        .withParameter("maxnode", expected(maxnode))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_set_mempolicy, mode, nodemask.as<const unsigned long *>(), maxnode));
    mock().expectOneCall("set_mempolicy").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_set_mempolicy, mode, nodemask.as<const unsigned long *>(), maxnode));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_set_mempolicy_home_node
TEST(EverySyscall, set_mempolicy_home_node) {
    mock_calls({"set_mempolicy_home_node"});
    const auto start = number<unsigned long>(10);
    const auto len = number<unsigned long>(11);
    const auto home_node = number<unsigned long>(12);
    const auto flags = number<unsigned long>(13);
    mock().expectOneCall("set_mempolicy_home_node")
        .withParameter("start", expected(start))
        .withParameter("len", expected(len))
        .withParameter("home_node", expected(home_node))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_set_mempolicy_home_node, start, len, home_node, flags));
    mock().expectOneCall("set_mempolicy_home_node").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_set_mempolicy_home_node, start, len, home_node, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_set_robust_list
TEST(EverySyscall, set_robust_list) {
    mock_calls({"set_robust_list"});
    Sample head{10};
    const auto size = number<size_t>(11);
    mock().expectOneCall("set_robust_list")
        .withParameter("head", static_cast<void*>(head.place()))
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_set_robust_list, head.as<struct robust_list_head *>(), size));
    mock().expectOneCall("set_robust_list").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_set_robust_list, head.as<struct robust_list_head *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_set_thread_area
TEST(EverySyscall, set_thread_area) {
    mock_calls({"set_thread_area"});
    Sample u_info{10};
    mock().expectOneCall("set_thread_area")
        .withParameter("u_info", static_cast<void*>(u_info.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_set_thread_area, u_info.as<struct user_desc *>()));
    mock().expectOneCall("set_thread_area").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_set_thread_area, u_info.as<struct user_desc *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_set_tid_address
TEST(EverySyscall, set_tid_address) {
    mock_calls({"set_tid_address"});
    Sample tidptr{10};
    mock().expectOneCall("set_tid_address")
        .withParameter("tidptr", static_cast<void*>(tidptr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_set_tid_address, tidptr.as<int *>()));
    mock().expectOneCall("set_tid_address").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_set_tid_address, tidptr.as<int *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setdomainname
TEST(EverySyscall, setdomainname) {
    mock_calls({"setdomainname"});
    Sample name{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("setdomainname")
        .withParameter("name", name.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setdomainname, name.as<const char *>(), size));
    mock().expectOneCall("setdomainname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setdomainname, name.as<const char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setfsgid
TEST(EverySyscall, setfsgid) {
    mock_calls({"setfsgid"});
    const auto fsgid = number<gid_t>(10);
    mock().expectOneCall("setfsgid")
        .withParameter("fsgid", expected(fsgid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setfsgid, fsgid));
    mock().expectOneCall("setfsgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setfsgid, fsgid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setfsuid
TEST(EverySyscall, setfsuid) {
    mock_calls({"setfsuid"});
    const auto fsuid = number<uid_t>(10);
    mock().expectOneCall("setfsuid")
        .withParameter("fsuid", expected(fsuid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setfsuid, fsuid));
    mock().expectOneCall("setfsuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setfsuid, fsuid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setgid
TEST(EverySyscall, setgid) {
    mock_calls({"setgid"});
    const auto gid = number<gid_t>(10);
    mock().expectOneCall("setgid")
        .withParameter("gid", expected(gid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setgid, gid));
    mock().expectOneCall("setgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setgid, gid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setgroups
TEST(EverySyscall, setgroups) {
    mock_calls({"setgroups"});
    const auto size = number<size_t>(2);
    Sample list{11};
    mock().expectOneCall("setgroups")
        .withParameter("size", expected(size))
        .withParameter("list", list.before(), static_cast<std::size_t>(size) * sizeof(std::remove_pointer_t<const gid_t *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setgroups, size, list.as<const gid_t *>()));
    mock().expectOneCall("setgroups").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setgroups, size, list.as<const gid_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sethostname
TEST(EverySyscall, sethostname) {
    mock_calls({"sethostname"});
    Sample name{10};
    const auto size = number<size_t>(2);
    mock().expectOneCall("sethostname")
        .withParameter("name", name.before(), size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sethostname, name.as<const char *>(), size));
    mock().expectOneCall("sethostname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sethostname, name.as<const char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setitimer
TEST(EverySyscall, setitimer) {
    mock_calls({"setitimer"});
    const auto which = number<__itimer_which_t>(10);
    Sample new_value{11};
    Sample old_value{12};
    mock().expectOneCall("setitimer")
        .withParameter("which", expected(which))
        .withParameter("new_value", new_value.before(), sizeof(std::remove_pointer_t<const struct itimerval *>))
        .withOutputParameterReturning("old_value", old_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setitimer, which, new_value.as<const struct itimerval *>(), old_value.as<struct itimerval *>()));
    old_value.check_written();
    mock().expectOneCall("setitimer").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setitimer, which, new_value.as<const struct itimerval *>(), old_value.as<struct itimerval *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setns
TEST(EverySyscall, setns) {
    mock_calls({"setns"});
    const auto fd = number<int>(10);
    const auto nstype = number<int>(11);
    mock().expectOneCall("setns")
        .withParameter("fd", expected(fd))
        .withParameter("nstype", expected(nstype))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setns, fd, nstype));
    mock().expectOneCall("setns").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setns, fd, nstype));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setpgid
TEST(EverySyscall, setpgid) {
    mock_calls({"setpgid"});
    const auto pid = number<pid_t>(10);
    const auto pgid = number<pid_t>(11);
    mock().expectOneCall("setpgid")
        .withParameter("pid", expected(pid))
        .withParameter("pgid", expected(pgid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setpgid, pid, pgid));
    mock().expectOneCall("setpgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setpgid, pid, pgid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setpriority
TEST(EverySyscall, setpriority) {
    mock_calls({"setpriority"});
    const auto which = number<__priority_which_t>(10);
    const auto who = number<id_t>(11);
    const auto prio = number<int>(12);
    mock().expectOneCall("setpriority")
        .withParameter("which", expected(which))
        .withParameter("who", expected(who))
        .withParameter("prio", expected(prio))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setpriority, which, who, prio));
    mock().expectOneCall("setpriority").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setpriority, which, who, prio));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setregid
TEST(EverySyscall, setregid) {
    mock_calls({"setregid"});
    const auto rgid = number<gid_t>(10);
    const auto egid = number<gid_t>(11);
    mock().expectOneCall("setregid")
        .withParameter("rgid", expected(rgid))
        .withParameter("egid", expected(egid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setregid, rgid, egid));
    mock().expectOneCall("setregid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setregid, rgid, egid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setresgid
TEST(EverySyscall, setresgid) {
    mock_calls({"setresgid"});
    const auto rgid = number<gid_t>(10);
    const auto egid = number<gid_t>(11);
    const auto sgid = number<gid_t>(12);
    mock().expectOneCall("setresgid")
        .withParameter("rgid", expected(rgid))
        .withParameter("egid", expected(egid))
        .withParameter("sgid", expected(sgid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setresgid, rgid, egid, sgid));
    mock().expectOneCall("setresgid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setresgid, rgid, egid, sgid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setresuid
TEST(EverySyscall, setresuid) {
    mock_calls({"setresuid"});
    const auto ruid = number<uid_t>(10);
    const auto euid = number<uid_t>(11);
    const auto suid = number<uid_t>(12);
    mock().expectOneCall("setresuid")
        .withParameter("ruid", expected(ruid))
        .withParameter("euid", expected(euid))
        .withParameter("suid", expected(suid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setresuid, ruid, euid, suid));
    mock().expectOneCall("setresuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setresuid, ruid, euid, suid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setreuid
TEST(EverySyscall, setreuid) {
    mock_calls({"setreuid"});
    const auto ruid = number<uid_t>(10);
    const auto euid = number<uid_t>(11);
    mock().expectOneCall("setreuid")
        .withParameter("ruid", expected(ruid))
        .withParameter("euid", expected(euid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setreuid, ruid, euid));
    mock().expectOneCall("setreuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setreuid, ruid, euid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setrlimit
TEST(EverySyscall, setrlimit) {
    mock_calls({"setrlimit"});
    const auto resource = number<__rlimit_resource_t>(10);
    Sample rlim{11};
    mock().expectOneCall("setrlimit")
        .withParameter("resource", expected(resource))
        .withParameter("rlim", rlim.before(), sizeof(std::remove_pointer_t<const struct rlimit *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setrlimit, resource, rlim.as<const struct rlimit *>()));
    mock().expectOneCall("setrlimit").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setrlimit, resource, rlim.as<const struct rlimit *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setsid
TEST(EverySyscall, setsid) {
    mock_calls({"setsid"});
    mock().expectOneCall("setsid")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setsid));
    mock().expectOneCall("setsid").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setsid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setsockopt
TEST(EverySyscall, setsockopt) {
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
    LONGS_EQUAL(7, ::syscall(SYS_setsockopt, sockfd, level, optname, optval.as<const void *>(), optlen));
    mock().expectOneCall("setsockopt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setsockopt, sockfd, level, optname, optval.as<const void *>(), optlen));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_settimeofday
TEST(EverySyscall, settimeofday) {
    mock_calls({"settimeofday"});
    Sample tv{10};
    Sample tz{11};
    mock().expectOneCall("settimeofday")
        .withParameter("tv", tv.before(), sizeof(std::remove_pointer_t<const struct timeval *>))
        .withParameter("tz", tz.before(), sizeof(std::remove_pointer_t<const struct timezone *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_settimeofday, tv.as<const struct timeval *>(), tz.as<const struct timezone *>()));
    mock().expectOneCall("settimeofday").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_settimeofday, tv.as<const struct timeval *>(), tz.as<const struct timezone *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setuid
TEST(EverySyscall, setuid) {
    mock_calls({"setuid"});
    const auto uid = number<uid_t>(10);
    mock().expectOneCall("setuid")
        .withParameter("uid", expected(uid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setuid, uid));
    mock().expectOneCall("setuid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setuid, uid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setxattr
TEST(EverySyscall, setxattr) {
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
    LONGS_EQUAL(7, ::syscall(SYS_setxattr, path, name, value.as<const void *>(), size, flags));
    mock().expectOneCall("setxattr").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setxattr, path, name, value.as<const void *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_setxattrat
TEST(EverySyscall, setxattrat) {
    mock_calls({"setxattrat"});
    const auto dfd = number<int>(10);
    const char* const pathname = "the pathname";
    const auto at_flags = number<unsigned int>(12);
    const char* const name = "the name";
    Sample uargs{14};
    const auto usize = number<size_t>(2);
    mock().expectOneCall("setxattrat")
        .withParameter("dfd", expected(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", expected(at_flags))
        .withParameter("name", name)
        .withParameter("uargs", uargs.before(), usize)
        .withParameter("usize", expected(usize))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_setxattrat, dfd, pathname, at_flags, name, uargs.as<const struct xattr_args *>(), usize));
    mock().expectOneCall("setxattrat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_setxattrat, dfd, pathname, at_flags, name, uargs.as<const struct xattr_args *>(), usize));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_shmat
TEST(EverySyscall, shmat) {
    mock_calls({"shmat"});
    const auto shmid = number<int>(10);
    Sample shmaddr{11};
    const auto shmflg = number<int>(12);
    mock().expectOneCall("shmat")
        .withParameter("shmid", expected(shmid))
        .withParameter("shmaddr", static_cast<const void*>(shmaddr.place()))
        .withParameter("shmflg", expected(shmflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_shmat, shmid, shmaddr.as<const void *>(), shmflg));
    mock().expectOneCall("shmat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_shmat, shmid, shmaddr.as<const void *>(), shmflg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_shmctl
TEST(EverySyscall, shmctl) {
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
    LONGS_EQUAL(7, ::syscall(SYS_shmctl, shmid, op, buf.as<struct shmid_ds *>()));
    buf.check_written();
    mock().expectOneCall("shmctl").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_shmctl, shmid, op, buf.as<struct shmid_ds *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_shmdt
TEST(EverySyscall, shmdt) {
    mock_calls({"shmdt"});
    Sample shmaddr{10};
    mock().expectOneCall("shmdt")
        .withParameter("shmaddr", static_cast<const void*>(shmaddr.place()))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_shmdt, shmaddr.as<const void *>()));
    mock().expectOneCall("shmdt").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_shmdt, shmaddr.as<const void *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_shmget
TEST(EverySyscall, shmget) {
    mock_calls({"shmget"});
    const auto key = number<key_t>(10);
    const auto size = number<size_t>(11);
    const auto shmflg = number<int>(12);
    mock().expectOneCall("shmget")
        .withParameter("key", expected(key))
        .withParameter("size", expected(size))
        .withParameter("shmflg", expected(shmflg))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_shmget, key, size, shmflg));
    mock().expectOneCall("shmget").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_shmget, key, size, shmflg));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_shutdown
TEST(EverySyscall, shutdown) {
    mock_calls({"shutdown"});
    const auto sockfd = number<int>(10);
    const auto how = number<int>(11);
    mock().expectOneCall("shutdown")
        .withParameter("sockfd", expected(sockfd))
        .withParameter("how", expected(how))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_shutdown, sockfd, how));
    mock().expectOneCall("shutdown").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_shutdown, sockfd, how));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sigaltstack
TEST(EverySyscall, sigaltstack) {
    mock_calls({"sigaltstack"});
    Sample ss{10};
    Sample old_ss{11};
    mock().expectOneCall("sigaltstack")
        .withParameter("ss", ss.before(), sizeof(std::remove_pointer_t<const stack_t *>))
        .withOutputParameterReturning("old_ss", old_ss.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sigaltstack, ss.as<const stack_t *>(), old_ss.as<stack_t *>()));
    old_ss.check_written();
    mock().expectOneCall("sigaltstack").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sigaltstack, ss.as<const stack_t *>(), old_ss.as<stack_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_signalfd
TEST(EverySyscall, signalfd) {
    mock_calls({"signalfd"});
    const auto ufd = number<int>(10);
    Sample user_mask{11};
    const auto sizemask = number<size_t>(12);
    mock().expectOneCall("signalfd")
        .withParameter("ufd", expected(ufd))
        .withParameter("user_mask", user_mask.before(), _NSIG / 8)
        .withParameter("sizemask", expected(sizemask))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_signalfd, ufd, user_mask.as<const sigset_t *>(), sizemask));
    mock().expectOneCall("signalfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_signalfd, ufd, user_mask.as<const sigset_t *>(), sizemask));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_signalfd4
TEST(EverySyscall, signalfd4) {
    mock_calls({"signalfd4"});
    const auto ufd = number<int>(10);
    Sample user_mask{11};
    const auto sizemask = number<size_t>(12);
    const auto flags = number<int>(13);
    mock().expectOneCall("signalfd4")
        .withParameter("ufd", expected(ufd))
        .withParameter("user_mask", user_mask.before(), _NSIG / 8)
        .withParameter("sizemask", expected(sizemask))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_signalfd4, ufd, user_mask.as<const sigset_t *>(), sizemask, flags));
    mock().expectOneCall("signalfd4").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_signalfd4, ufd, user_mask.as<const sigset_t *>(), sizemask, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_socket
TEST(EverySyscall, socket) {
    mock_calls({"socket"});
    const auto domain = number<int>(10);
    const auto type = number<int>(11);
    const auto protocol = number<int>(12);
    mock().expectOneCall("socket")
        .withParameter("domain", expected(domain))
        .withParameter("type", expected(type))
        .withParameter("protocol", expected(protocol))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_socket, domain, type, protocol));
    mock().expectOneCall("socket").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_socket, domain, type, protocol));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_socketpair
TEST(EverySyscall, socketpair) {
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
    LONGS_EQUAL(7, ::syscall(SYS_socketpair, domain, type, protocol, sv.as<int *>()));
    sv.check_written();
    mock().expectOneCall("socketpair").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_socketpair, domain, type, protocol, sv.as<int *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_splice
TEST(EverySyscall, splice) {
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
    LONGS_EQUAL(7, ::syscall(SYS_splice, fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    off_in.check_written();
    off_out.check_written();
    mock().expectOneCall("splice").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_splice, fd_in, off_in.as<off_t *>(), fd_out, off_out.as<off_t *>(), size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_stat
TEST(EverySyscall, stat) {
    mock_calls({"stat"});
    const char* const path = "the path";
    Sample statbuf{11};
    mock().expectOneCall("stat")
        .withParameter("path", path)
        .withOutputParameterReturning("statbuf", statbuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_stat, path, statbuf.as<struct stat *>()));
    statbuf.check_written();
    mock().expectOneCall("stat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_stat, path, statbuf.as<struct stat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_statfs
TEST(EverySyscall, statfs) {
    mock_calls({"statfs"});
    const char* const path = "the path";
    Sample buf{11};
    mock().expectOneCall("statfs")
        .withParameter("path", path)
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_statfs, path, buf.as<struct statfs *>()));
    buf.check_written();
    mock().expectOneCall("statfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_statfs, path, buf.as<struct statfs *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_statmount
TEST(EverySyscall, statmount) {
    mock_calls({"statmount"});
    Sample req{10};
    Sample smbuf{11};
    const auto bufsize = number<size_t>(12);
    const auto flags = number<unsigned long>(13);
    mock().expectOneCall("statmount")
        .withParameter("req", req.before(), req.sized(24))
        .withOutputParameterReturning("smbuf", smbuf.after(), Sample::size)
        .withParameter("bufsize", expected(bufsize))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_statmount, req.as<struct mnt_id_req *>(), smbuf.as<struct statmount *>(), bufsize, flags));
    smbuf.check_written();
    mock().expectOneCall("statmount").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_statmount, req.as<struct mnt_id_req *>(), smbuf.as<struct statmount *>(), bufsize, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_statx
TEST(EverySyscall, statx) {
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
    LONGS_EQUAL(7, ::syscall(SYS_statx, dirfd, path, flags, mask, statxbuf.as<struct statx *>()));
    statxbuf.check_written();
    mock().expectOneCall("statx").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_statx, dirfd, path, flags, mask, statxbuf.as<struct statx *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_swapoff
TEST(EverySyscall, swapoff) {
    mock_calls({"swapoff"});
    const char* const path = "the path";
    mock().expectOneCall("swapoff")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_swapoff, path));
    mock().expectOneCall("swapoff").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_swapoff, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_swapon
TEST(EverySyscall, swapon) {
    mock_calls({"swapon"});
    const char* const path = "the path";
    const auto swapflags = number<int>(11);
    mock().expectOneCall("swapon")
        .withParameter("path", path)
        .withParameter("swapflags", expected(swapflags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_swapon, path, swapflags));
    mock().expectOneCall("swapon").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_swapon, path, swapflags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_symlink
TEST(EverySyscall, symlink) {
    mock_calls({"symlink"});
    const char* const target = "the target";
    const char* const linkpath = "the linkpath";
    mock().expectOneCall("symlink")
        .withParameter("target", target)
        .withParameter("linkpath", linkpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_symlink, target, linkpath));
    mock().expectOneCall("symlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_symlink, target, linkpath));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_symlinkat
TEST(EverySyscall, symlinkat) {
    mock_calls({"symlinkat"});
    const char* const target = "the target";
    const auto newdirfd = number<int>(11);
    const char* const linkpath = "the linkpath";
    mock().expectOneCall("symlinkat")
        .withParameter("target", target)
        .withParameter("newdirfd", expected(newdirfd))
        .withParameter("linkpath", linkpath)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_symlinkat, target, newdirfd, linkpath));
    mock().expectOneCall("symlinkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_symlinkat, target, newdirfd, linkpath));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sync
TEST(EverySyscall, sync) {
    mock_calls({"sync"});
    mock().expectOneCall("sync")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sync));
    mock().expectOneCall("sync").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sync));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sync_file_range
TEST(EverySyscall, sync_file_range) {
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
    LONGS_EQUAL(7, ::syscall(SYS_sync_file_range, fd, offset, nbytes, flags));
    mock().expectOneCall("sync_file_range").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sync_file_range, fd, offset, nbytes, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_syncfs
TEST(EverySyscall, syncfs) {
    mock_calls({"syncfs"});
    const auto fd = number<int>(10);
    mock().expectOneCall("syncfs")
        .withParameter("fd", expected(fd))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_syncfs, fd));
    mock().expectOneCall("syncfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_syncfs, fd));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sysfs
TEST(EverySyscall, sysfs) {
    mock_calls({"sysfs"});
    const auto option = number<int>(10);
    mock().expectOneCall("sysfs")
        .withParameter("option", expected(option))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sysfs, option));
    mock().expectOneCall("sysfs").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sysfs, option));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_sysinfo
TEST(EverySyscall, sysinfo) {
    mock_calls({"sysinfo"});
    Sample info{10};
    mock().expectOneCall("sysinfo")
        .withOutputParameterReturning("info", info.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_sysinfo, info.as<struct sysinfo *>()));
    info.check_written();
    mock().expectOneCall("sysinfo").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_sysinfo, info.as<struct sysinfo *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_syslog
TEST(EverySyscall, syslog) {
    mock_calls({"syslog"});
    const auto type = number<int>(10);
    Sample bufp{11};
    const auto size = number<int>(12);
    mock().expectOneCall("syslog")
        .withParameter("type", expected(type))
        .withOutputParameterReturning("bufp", bufp.after(), Sample::size)
        .withParameter("size", expected(size))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_syslog, type, bufp.as<char *>(), size));
    bufp.check_written();
    mock().expectOneCall("syslog").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_syslog, type, bufp.as<char *>(), size));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_tee
TEST(EverySyscall, tee) {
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
    LONGS_EQUAL(7, ::syscall(SYS_tee, fd_in, fd_out, size, flags));
    mock().expectOneCall("tee").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_tee, fd_in, fd_out, size, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_tgkill
TEST(EverySyscall, tgkill) {
    mock_calls({"tgkill"});
    const auto tgid = number<pid_t>(10);
    const auto tid = number<pid_t>(11);
    const auto sig = number<int>(12);
    mock().expectOneCall("tgkill")
        .withParameter("tgid", expected(tgid))
        .withParameter("tid", expected(tid))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_tgkill, tgid, tid, sig));
    mock().expectOneCall("tgkill").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_tgkill, tgid, tid, sig));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_time
TEST(EverySyscall, time) {
    mock_calls({"time"});
    Sample tloc{10};
    mock().expectOneCall("time")
        .withOutputParameterReturning("tloc", tloc.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_time, tloc.as<time_t *>()));
    tloc.check_written();
    mock().expectOneCall("time").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_time, tloc.as<time_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timer_create
TEST(EverySyscall, timer_create) {
    mock_calls({"timer_create"});
    const auto clockid = number<clockid_t>(10);
    Sample sevp{11};
    Sample timerid{12};
    mock().expectOneCall("timer_create")
        .withParameter("clockid", expected(clockid))
        .withParameter("sevp", sevp.before(), sizeof(std::remove_pointer_t<struct sigevent *>))
        .withOutputParameterReturning("timerid", timerid.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_timer_create, clockid, sevp.as<struct sigevent *>(), timerid.as<timer_t *>()));
    timerid.check_written();
    mock().expectOneCall("timer_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timer_create, clockid, sevp.as<struct sigevent *>(), timerid.as<timer_t *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timer_delete
TEST(EverySyscall, timer_delete) {
    mock_calls({"timer_delete"});
    const auto timerid = number<timer_t>(10);
    mock().expectOneCall("timer_delete")
        .withParameter("timerid", expected(timerid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_timer_delete, timerid));
    mock().expectOneCall("timer_delete").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timer_delete, timerid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timer_getoverrun
TEST(EverySyscall, timer_getoverrun) {
    mock_calls({"timer_getoverrun"});
    const auto timerid = number<timer_t>(10);
    mock().expectOneCall("timer_getoverrun")
        .withParameter("timerid", expected(timerid))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_timer_getoverrun, timerid));
    mock().expectOneCall("timer_getoverrun").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timer_getoverrun, timerid));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timer_gettime
TEST(EverySyscall, timer_gettime) {
    mock_calls({"timer_gettime"});
    const auto timerid = number<timer_t>(10);
    Sample curr_value{11};
    mock().expectOneCall("timer_gettime")
        .withParameter("timerid", expected(timerid))
        .withOutputParameterReturning("curr_value", curr_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_timer_gettime, timerid, curr_value.as<struct itimerspec *>()));
    curr_value.check_written();
    mock().expectOneCall("timer_gettime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timer_gettime, timerid, curr_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timer_settime
TEST(EverySyscall, timer_settime) {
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
    LONGS_EQUAL(7, ::syscall(SYS_timer_settime, timerid, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    old_value.check_written();
    mock().expectOneCall("timer_settime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timer_settime, timerid, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timerfd_create
TEST(EverySyscall, timerfd_create) {
    mock_calls({"timerfd_create"});
    const auto clockid = number<int>(10);
    const auto flags = number<int>(11);
    mock().expectOneCall("timerfd_create")
        .withParameter("clockid", expected(clockid))
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_timerfd_create, clockid, flags));
    mock().expectOneCall("timerfd_create").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timerfd_create, clockid, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timerfd_gettime
TEST(EverySyscall, timerfd_gettime) {
    mock_calls({"timerfd_gettime"});
    const auto fd = number<int>(10);
    Sample curr_value{11};
    mock().expectOneCall("timerfd_gettime")
        .withParameter("fd", expected(fd))
        .withOutputParameterReturning("curr_value", curr_value.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_timerfd_gettime, fd, curr_value.as<struct itimerspec *>()));
    curr_value.check_written();
    mock().expectOneCall("timerfd_gettime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timerfd_gettime, fd, curr_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_timerfd_settime
TEST(EverySyscall, timerfd_settime) {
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
    LONGS_EQUAL(7, ::syscall(SYS_timerfd_settime, fd, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    old_value.check_written();
    mock().expectOneCall("timerfd_settime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_timerfd_settime, fd, flags, new_value.as<const struct itimerspec *>(), old_value.as<struct itimerspec *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_times
TEST(EverySyscall, times) {
    mock_calls({"times"});
    Sample buf{10};
    mock().expectOneCall("times")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_times, buf.as<struct tms *>()));
    buf.check_written();
    mock().expectOneCall("times").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_times, buf.as<struct tms *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_tkill
TEST(EverySyscall, tkill) {
    mock_calls({"tkill"});
    const auto tid = number<pid_t>(10);
    const auto sig = number<int>(11);
    mock().expectOneCall("tkill")
        .withParameter("tid", expected(tid))
        .withParameter("sig", expected(sig))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_tkill, tid, sig));
    mock().expectOneCall("tkill").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_tkill, tid, sig));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_truncate
TEST(EverySyscall, truncate) {
    mock_calls({"truncate"});
    const char* const path = "the path";
    const auto length = number<off_t>(11);
    mock().expectOneCall("truncate")
        .withParameter("path", path)
        .withParameter("length", expected(length))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_truncate, path, length));
    mock().expectOneCall("truncate").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_truncate, path, length));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_umask
TEST(EverySyscall, umask) {
    mock_calls({"umask"});
    const auto mask = number<mode_t>(10);
    mock().expectOneCall("umask")
        .withParameter("mask", expected(mask))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_umask, mask));
    mock().expectOneCall("umask").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_umask, mask));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_umount2
TEST(EverySyscall, umount2) {
    mock_calls({"umount2"});
    const char* const target = "the target";
    const auto flags = number<int>(11);
    mock().expectOneCall("umount2")
        .withParameter("target", target)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_umount2, target, flags));
    mock().expectOneCall("umount2").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_umount2, target, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_uname
TEST(EverySyscall, uname) {
    mock_calls({"uname"});
    Sample buf{10};
    mock().expectOneCall("uname")
        .withOutputParameterReturning("buf", buf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_uname, buf.as<struct utsname *>()));
    buf.check_written();
    mock().expectOneCall("uname").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_uname, buf.as<struct utsname *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_unlink
TEST(EverySyscall, unlink) {
    mock_calls({"unlink"});
    const char* const path = "the path";
    mock().expectOneCall("unlink")
        .withParameter("path", path)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_unlink, path));
    mock().expectOneCall("unlink").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_unlink, path));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_unlinkat
TEST(EverySyscall, unlinkat) {
    mock_calls({"unlinkat"});
    const auto dirfd = number<int>(10);
    const char* const path = "the path";
    const auto flags = number<int>(12);
    mock().expectOneCall("unlinkat")
        .withParameter("dirfd", expected(dirfd))
        .withParameter("path", path)
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_unlinkat, dirfd, path, flags));
    mock().expectOneCall("unlinkat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_unlinkat, dirfd, path, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_unshare
TEST(EverySyscall, unshare) {
    mock_calls({"unshare"});
    const auto flags = number<int>(10);
    mock().expectOneCall("unshare")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_unshare, flags));
    mock().expectOneCall("unshare").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_unshare, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_uselib
TEST(EverySyscall, uselib) {
    mock_calls({"uselib"});
    const char* const library = "the library";
    mock().expectOneCall("uselib")
        .withParameter("library", library)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_uselib, library));
    mock().expectOneCall("uselib").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_uselib, library));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_userfaultfd
TEST(EverySyscall, userfaultfd) {
    mock_calls({"userfaultfd"});
    const auto flags = number<int>(10);
    mock().expectOneCall("userfaultfd")
        .withParameter("flags", expected(flags))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_userfaultfd, flags));
    mock().expectOneCall("userfaultfd").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_userfaultfd, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_ustat
TEST(EverySyscall, ustat) {
    mock_calls({"ustat"});
    const auto dev = number<dev_t>(10);
    Sample ubuf{11};
    mock().expectOneCall("ustat")
        .withParameter("dev", expected(dev))
        .withOutputParameterReturning("ubuf", ubuf.after(), Sample::size)
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_ustat, dev, ubuf.as<struct ustat *>()));
    ubuf.check_written();
    mock().expectOneCall("ustat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_ustat, dev, ubuf.as<struct ustat *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_utime
TEST(EverySyscall, utime) {
    mock_calls({"utime"});
    const char* const path = "the path";
    Sample times{11};
    mock().expectOneCall("utime")
        .withParameter("path", path)
        .withParameter("times", times.before(), sizeof(std::remove_pointer_t<const struct utimbuf *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_utime, path, times.as<const struct utimbuf *>()));
    mock().expectOneCall("utime").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_utime, path, times.as<const struct utimbuf *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_utimensat
TEST(EverySyscall, utimensat) {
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
    LONGS_EQUAL(7, ::syscall(SYS_utimensat, dirfd, path, times.as<const struct timespec *>(), flags));
    mock().expectOneCall("utimensat").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_utimensat, dirfd, path, times.as<const struct timespec *>(), flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_utimes
TEST(EverySyscall, utimes) {
    mock_calls({"utimes"});
    const char* const path = "the path";
    Sample times{11};
    mock().expectOneCall("utimes")
        .withParameter("path", path)
        .withParameter("times", times.before(), static_cast<std::size_t>(2) * sizeof(std::remove_pointer_t<const struct timeval *>))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_utimes, path, times.as<const struct timeval *>()));
    mock().expectOneCall("utimes").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_utimes, path, times.as<const struct timeval *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_vhangup
TEST(EverySyscall, vhangup) {
    mock_calls({"vhangup"});
    mock().expectOneCall("vhangup")
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_vhangup));
    mock().expectOneCall("vhangup").andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_vhangup));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_vmsplice
TEST(EverySyscall, vmsplice) {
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
    LONGS_EQUAL(7, ::syscall(SYS_vmsplice, fd, iov.as<const struct iovec *>(), nr_segs, flags));
    mock().expectOneCall("vmsplice").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_vmsplice, fd, iov.as<const struct iovec *>(), nr_segs, flags));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_wait4
TEST(EverySyscall, wait4) {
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
    LONGS_EQUAL(7, ::syscall(SYS_wait4, pid, wstatus.as<int *>(), options, rusage.as<struct rusage *>()));
    wstatus.check_written();
    rusage.check_written();
    mock().expectOneCall("wait4").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_wait4, pid, wstatus.as<int *>(), options, rusage.as<struct rusage *>()));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_waitid
TEST(EverySyscall, waitid) {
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
    LONGS_EQUAL(7, ::syscall(SYS_waitid, idtype, id, infop.as<siginfo_t *>(), options));
    infop.check_written();
    mock().expectOneCall("waitid").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_waitid, idtype, id, infop.as<siginfo_t *>(), options));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_write
TEST(EverySyscall, write) {
    mock_calls({"write"});
    const auto fd = number<int>(10);
    Sample buf{11};
    const auto count = number<size_t>(2);
    mock().expectOneCall("write")
        .withParameter("fd", expected(fd))
        .withParameter("buf", buf.before(), count)
        .withParameter("count", expected(count))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_write, fd, buf.as<const void *>(), count));
    mock().expectOneCall("write").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_write, fd, buf.as<const void *>(), count));
    LONGS_EQUAL(EPERM, errno);
}
#endif

#ifdef SYS_writev
TEST(EverySyscall, writev) {
    mock_calls({"writev"});
    const auto fd = number<int>(10);
    Sample iov{11};
    const auto iovcnt = number<int>(2);
    mock().expectOneCall("writev")
        .withParameter("fd", expected(fd))
        .withParameter("iov", iov.before(), static_cast<std::size_t>(iovcnt) * sizeof(std::remove_pointer_t<const struct iovec *>))
        .withParameter("iovcnt", expected(iovcnt))
        .andReturnValue(7);
    LONGS_EQUAL(7, ::syscall(SYS_writev, fd, iov.as<const struct iovec *>(), iovcnt));
    mock().expectOneCall("writev").ignoreOtherParameters().andReturnValue(-EPERM);
    errno = 0;
    LONGS_EQUAL(-1, ::syscall(SYS_writev, fd, iov.as<const struct iovec *>(), iovcnt));
    LONGS_EQUAL(EPERM, errno);
}
#endif
