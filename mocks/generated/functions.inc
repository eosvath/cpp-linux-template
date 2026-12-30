// SPDX-License-Identifier: Apache-2.0
// Made by tools/make_syscall_mocks.py from mocks/syscalls.def. Change those, not this.

// void _exit(int status);
MockActualCall& call__exit(int status) {
    return mock().actualCall("_exit")
        .withParameter("status", plain(status));
}
WRAPPED(_exit);
void __wrap__exit(int status) QUIET(_exit) {
    if (is_mocked("_exit")) {
        end_test(call__exit(status));
    }
    __real__exit(status);
}

// int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen /* in, out */);
MockActualCall& call_accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen) {
    return mock().actualCall("accept")
        .withParameter("sockfd", plain(sockfd))
        .withOutputParameter("addr", output(addr))
        .withParameter("addrlen", bytes(addrlen), addrlen == nullptr ? 0 : size_of(addrlen))
        .withOutputParameter("addrlen", output(addrlen));
}
WRAPPED(accept);
int __wrap_accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen) QUIET(accept) {
    if (is_mocked("accept")) {
        return answer<int>(call_accept(sockfd, addr, addrlen));
    }
    return __real_accept(sockfd, addr, addrlen);
}

// int accept4(int sockfd, struct sockaddr *addr, socklen_t *addrlen /* in, out */, int flags);
MockActualCall& call_accept4(int sockfd, struct sockaddr *addr, socklen_t *addrlen, int flags) {
    return mock().actualCall("accept4")
        .withParameter("sockfd", plain(sockfd))
        .withOutputParameter("addr", output(addr))
        .withParameter("addrlen", bytes(addrlen), addrlen == nullptr ? 0 : size_of(addrlen))
        .withOutputParameter("addrlen", output(addrlen))
        .withParameter("flags", plain(flags));
}
WRAPPED(accept4);
int __wrap_accept4(int sockfd, struct sockaddr *addr, socklen_t *addrlen, int flags) QUIET(accept4) {
    if (is_mocked("accept4")) {
        return answer<int>(call_accept4(sockfd, addr, addrlen, flags));
    }
    return __real_accept4(sockfd, addr, addrlen, flags);
}

// int access(const char *path, int mode);
MockActualCall& call_access(const char *path, int mode) {
    return mock().actualCall("access")
        .withParameter("path", path)
        .withParameter("mode", plain(mode));
}
WRAPPED(access);
int __wrap_access(const char *path, int mode) QUIET(access) {
    if (is_mocked("access")) {
        return answer<int>(call_access(path, mode));
    }
    return __real_access(path, mode);
}

// int acct(const char *path);
MockActualCall& call_acct(const char *path) {
    return mock().actualCall("acct")
        .withParameter("path", path);
}
WRAPPED(acct);
int __wrap_acct(const char *path) QUIET(acct) {
    if (is_mocked("acct")) {
        return answer<int>(call_acct(path));
    }
    return __real_acct(path);
}

// int adjtimex(struct timex *buf /* in, out */);
MockActualCall& call_adjtimex(struct timex *buf) {
    return mock().actualCall("adjtimex")
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size_of(buf))
        .withOutputParameter("buf", output(buf));
}
WRAPPED(adjtimex);
int __wrap_adjtimex(struct timex *buf) QUIET(adjtimex) {
    if (is_mocked("adjtimex")) {
        return answer<int>(call_adjtimex(buf));
    }
    return __real_adjtimex(buf);
}

// unsigned int alarm(unsigned int seconds);
MockActualCall& call_alarm(unsigned int seconds) {
    return mock().actualCall("alarm")
        .withParameter("seconds", plain(seconds));
}
WRAPPED(alarm);
unsigned int __wrap_alarm(unsigned int seconds) QUIET(alarm) {
    if (is_mocked("alarm")) {
        return answer<unsigned int>(call_alarm(seconds));
    }
    return __real_alarm(seconds);
}

// int bind(int sockfd, const struct sockaddr *addr /* in: addrlen bytes */, socklen_t addrlen);
MockActualCall& call_bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen) {
    return mock().actualCall("bind")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("addr", bytes(addr), addr == nullptr ? 0 : addrlen)
        .withParameter("addrlen", plain(addrlen));
}
WRAPPED(bind);
int __wrap_bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen) QUIET(bind) {
    if (is_mocked("bind")) {
        return answer<int>(call_bind(sockfd, addr, addrlen));
    }
    return __real_bind(sockfd, addr, addrlen);
}

// int brk(void *addr);
MockActualCall& call_brk(void *addr) {
    return mock().actualCall("brk")
        .withParameter("addr", address(addr));
}
WRAPPED(brk);
int __wrap_brk(void *addr) QUIET(brk) {
    if (is_mocked("brk")) {
        return answer<int>(call_brk(addr));
    }
    return __real_brk(addr);
}

// int chdir(const char *path);
MockActualCall& call_chdir(const char *path) {
    return mock().actualCall("chdir")
        .withParameter("path", path);
}
WRAPPED(chdir);
int __wrap_chdir(const char *path) QUIET(chdir) {
    if (is_mocked("chdir")) {
        return answer<int>(call_chdir(path));
    }
    return __real_chdir(path);
}

// int chmod(const char *path, mode_t mode);
MockActualCall& call_chmod(const char *path, mode_t mode) {
    return mock().actualCall("chmod")
        .withParameter("path", path)
        .withParameter("mode", plain(mode));
}
WRAPPED(chmod);
int __wrap_chmod(const char *path, mode_t mode) QUIET(chmod) {
    if (is_mocked("chmod")) {
        return answer<int>(call_chmod(path, mode));
    }
    return __real_chmod(path, mode);
}

// int chown(const char *path, uid_t owner, gid_t group);
MockActualCall& call_chown(const char *path, uid_t owner, gid_t group) {
    return mock().actualCall("chown")
        .withParameter("path", path)
        .withParameter("owner", plain(owner))
        .withParameter("group", plain(group));
}
WRAPPED(chown);
int __wrap_chown(const char *path, uid_t owner, gid_t group) QUIET(chown) {
    if (is_mocked("chown")) {
        return answer<int>(call_chown(path, owner, group));
    }
    return __real_chown(path, owner, group);
}

// int chroot(const char *path);
MockActualCall& call_chroot(const char *path) {
    return mock().actualCall("chroot")
        .withParameter("path", path);
}
WRAPPED(chroot);
int __wrap_chroot(const char *path) QUIET(chroot) {
    if (is_mocked("chroot")) {
        return answer<int>(call_chroot(path));
    }
    return __real_chroot(path);
}

// int clock_adjtime(clockid_t clk_id, struct timex *buf /* in, out */);
MockActualCall& call_clock_adjtime(clockid_t clk_id, struct timex *buf) {
    return mock().actualCall("clock_adjtime")
        .withParameter("clk_id", plain(clk_id))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size_of(buf))
        .withOutputParameter("buf", output(buf));
}
WRAPPED(clock_adjtime);
int __wrap_clock_adjtime(clockid_t clk_id, struct timex *buf) QUIET(clock_adjtime) {
    if (is_mocked("clock_adjtime")) {
        return answer<int>(call_clock_adjtime(clk_id, buf));
    }
    return __real_clock_adjtime(clk_id, buf);
}

// int clock_getres(clockid_t clockid, struct timespec *res);
MockActualCall& call_clock_getres(clockid_t clockid, struct timespec *res) {
    return mock().actualCall("clock_getres")
        .withParameter("clockid", plain(clockid))
        .withOutputParameter("res", output(res));
}
WRAPPED(clock_getres);
int __wrap_clock_getres(clockid_t clockid, struct timespec *res) QUIET(clock_getres) {
    if (is_mocked("clock_getres")) {
        return answer<int>(call_clock_getres(clockid, res));
    }
    return __real_clock_getres(clockid, res);
}

// int clock_gettime(clockid_t clockid, struct timespec *tp);
MockActualCall& call_clock_gettime(clockid_t clockid, struct timespec *tp) {
    return mock().actualCall("clock_gettime")
        .withParameter("clockid", plain(clockid))
        .withOutputParameter("tp", output(tp));
}
WRAPPED(clock_gettime);
int __wrap_clock_gettime(clockid_t clockid, struct timespec *tp) QUIET(clock_gettime) {
    if (is_mocked("clock_gettime")) {
        return answer<int>(call_clock_gettime(clockid, tp));
    }
    return __real_clock_gettime(clockid, tp);
}

// int clock_nanosleep(clockid_t clockid, int flags, const struct timespec *t, struct timespec *remain);
MockActualCall& call_clock_nanosleep(clockid_t clockid, int flags, const struct timespec *t, struct timespec *remain) {
    return mock().actualCall("clock_nanosleep")
        .withParameter("clockid", plain(clockid))
        .withParameter("flags", plain(flags))
        .withParameter("t", bytes(t), t == nullptr ? 0 : size_of(t))
        .withOutputParameter("remain", output(remain));
}
WRAPPED(clock_nanosleep);
int __wrap_clock_nanosleep(clockid_t clockid, int flags, const struct timespec *t, struct timespec *remain) QUIET(clock_nanosleep) {
    if (is_mocked("clock_nanosleep")) {
        return error_of(call_clock_nanosleep(clockid, flags, t, remain));
    }
    return __real_clock_nanosleep(clockid, flags, t, remain);
}

// int clock_settime(clockid_t clockid, const struct timespec *tp);
MockActualCall& call_clock_settime(clockid_t clockid, const struct timespec *tp) {
    return mock().actualCall("clock_settime")
        .withParameter("clockid", plain(clockid))
        .withParameter("tp", bytes(tp), tp == nullptr ? 0 : size_of(tp));
}
WRAPPED(clock_settime);
int __wrap_clock_settime(clockid_t clockid, const struct timespec *tp) QUIET(clock_settime) {
    if (is_mocked("clock_settime")) {
        return answer<int>(call_clock_settime(clockid, tp));
    }
    return __real_clock_settime(clockid, tp);
}

// int close(int fd);
MockActualCall& call_close(int fd) {
    return mock().actualCall("close")
        .withParameter("fd", plain(fd));
}
WRAPPED(close);
int __wrap_close(int fd) QUIET(close) {
    if (is_mocked("close")) {
        return answer<int>(call_close(fd));
    }
    return __real_close(fd);
}

#if __GLIBC_PREREQ(2, 34)
// int close_range(unsigned int first, unsigned int last, int flags);
MockActualCall& call_close_range(unsigned int first, unsigned int last, int flags) {
    return mock().actualCall("close_range")
        .withParameter("first", plain(first))
        .withParameter("last", plain(last))
        .withParameter("flags", plain(flags));
}
WRAPPED(close_range);
int __wrap_close_range(unsigned int first, unsigned int last, int flags) QUIET(close_range) {
    if (is_mocked("close_range")) {
        return answer<int>(call_close_range(first, last, flags));
    }
    return __real_close_range(first, last, flags);
}
#endif

// int connect(int sockfd, const struct sockaddr *addr /* in: addrlen bytes */, socklen_t addrlen);
MockActualCall& call_connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen) {
    return mock().actualCall("connect")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("addr", bytes(addr), addr == nullptr ? 0 : addrlen)
        .withParameter("addrlen", plain(addrlen));
}
WRAPPED(connect);
int __wrap_connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen) QUIET(connect) {
    if (is_mocked("connect")) {
        return answer<int>(call_connect(sockfd, addr, addrlen));
    }
    return __real_connect(sockfd, addr, addrlen);
}

// ssize_t copy_file_range(int fd_in, off_t *off_in /* in, out */, int fd_out, off_t *off_out /* in, out */, size_t size, unsigned int flags);
MockActualCall& call_copy_file_range(int fd_in, off_t *off_in, int fd_out, off_t *off_out, size_t size, unsigned int flags) {
    return mock().actualCall("copy_file_range")
        .withParameter("fd_in", plain(fd_in))
        .withParameter("off_in", bytes(off_in), off_in == nullptr ? 0 : size_of(off_in))
        .withOutputParameter("off_in", output(off_in))
        .withParameter("fd_out", plain(fd_out))
        .withParameter("off_out", bytes(off_out), off_out == nullptr ? 0 : size_of(off_out))
        .withOutputParameter("off_out", output(off_out))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(copy_file_range);
ssize_t __wrap_copy_file_range(int fd_in, off_t *off_in, int fd_out, off_t *off_out, size_t size, unsigned int flags) QUIET(copy_file_range) {
    if (is_mocked("copy_file_range")) {
        return answer<ssize_t>(call_copy_file_range(fd_in, off_in, fd_out, off_out, size, flags));
    }
    return __real_copy_file_range(fd_in, off_in, fd_out, off_out, size, flags);
}

// int creat(const char *path, mode_t mode);
MockActualCall& call_creat(const char *path, mode_t mode) {
    return mock().actualCall("creat")
        .withParameter("path", path)
        .withParameter("mode", plain(mode));
}
WRAPPED(creat);
int __wrap_creat(const char *path, mode_t mode) QUIET(creat) {
    if (is_mocked("creat")) {
        return answer<int>(call_creat(path, mode));
    }
    return __real_creat(path, mode);
}

// int dup(int oldfd);
MockActualCall& call_dup(int oldfd) {
    return mock().actualCall("dup")
        .withParameter("oldfd", plain(oldfd));
}
WRAPPED(dup);
int __wrap_dup(int oldfd) QUIET(dup) {
    if (is_mocked("dup")) {
        return answer<int>(call_dup(oldfd));
    }
    return __real_dup(oldfd);
}

// int dup2(int oldfd, int newfd);
MockActualCall& call_dup2(int oldfd, int newfd) {
    return mock().actualCall("dup2")
        .withParameter("oldfd", plain(oldfd))
        .withParameter("newfd", plain(newfd));
}
WRAPPED(dup2);
int __wrap_dup2(int oldfd, int newfd) QUIET(dup2) {
    if (is_mocked("dup2")) {
        return answer<int>(call_dup2(oldfd, newfd));
    }
    return __real_dup2(oldfd, newfd);
}

// int dup3(int oldfd, int newfd, int flags);
MockActualCall& call_dup3(int oldfd, int newfd, int flags) {
    return mock().actualCall("dup3")
        .withParameter("oldfd", plain(oldfd))
        .withParameter("newfd", plain(newfd))
        .withParameter("flags", plain(flags));
}
WRAPPED(dup3);
int __wrap_dup3(int oldfd, int newfd, int flags) QUIET(dup3) {
    if (is_mocked("dup3")) {
        return answer<int>(call_dup3(oldfd, newfd, flags));
    }
    return __real_dup3(oldfd, newfd, flags);
}

// int epoll_create(int size);
MockActualCall& call_epoll_create(int size) {
    return mock().actualCall("epoll_create")
        .withParameter("size", plain(size));
}
WRAPPED(epoll_create);
int __wrap_epoll_create(int size) QUIET(epoll_create) {
    if (is_mocked("epoll_create")) {
        return answer<int>(call_epoll_create(size));
    }
    return __real_epoll_create(size);
}

// int epoll_create1(int flags);
MockActualCall& call_epoll_create1(int flags) {
    return mock().actualCall("epoll_create1")
        .withParameter("flags", plain(flags));
}
WRAPPED(epoll_create1);
int __wrap_epoll_create1(int flags) QUIET(epoll_create1) {
    if (is_mocked("epoll_create1")) {
        return answer<int>(call_epoll_create1(flags));
    }
    return __real_epoll_create1(flags);
}

// int epoll_ctl(int epfd, int op, int fd, struct epoll_event *event /* in */);
MockActualCall& call_epoll_ctl(int epfd, int op, int fd, struct epoll_event *event) {
    return mock().actualCall("epoll_ctl")
        .withParameter("epfd", plain(epfd))
        .withParameter("op", plain(op))
        .withParameter("fd", plain(fd))
        .withParameter("event", bytes(event), event == nullptr ? 0 : size_of(event));
}
WRAPPED(epoll_ctl);
int __wrap_epoll_ctl(int epfd, int op, int fd, struct epoll_event *event) QUIET(epoll_ctl) {
    if (is_mocked("epoll_ctl")) {
        return answer<int>(call_epoll_ctl(epfd, op, fd, event));
    }
    return __real_epoll_ctl(epfd, op, fd, event);
}

// int epoll_pwait(int epfd, struct epoll_event events[n], int n, int timeout, const sigset_t *sigmask);
MockActualCall& call_epoll_pwait(int epfd, struct epoll_event *events, int n, int timeout, const sigset_t *sigmask) {
    return mock().actualCall("epoll_pwait")
        .withParameter("epfd", plain(epfd))
        .withOutputParameter("events", output(events))
        .withParameter("n", plain(n))
        .withParameter("timeout", plain(timeout))
        .withParameter("sigmask", bytes(sigmask), sigmask == nullptr ? 0 : size_of(sigmask));
}
WRAPPED(epoll_pwait);
int __wrap_epoll_pwait(int epfd, struct epoll_event *events, int n, int timeout, const sigset_t *sigmask) QUIET(epoll_pwait) {
    if (is_mocked("epoll_pwait")) {
        return answer<int>(call_epoll_pwait(epfd, events, n, timeout, sigmask));
    }
    return __real_epoll_pwait(epfd, events, n, timeout, sigmask);
}

#if __GLIBC_PREREQ(2, 35)
// int epoll_pwait2(int epfd, struct epoll_event events[n], int n, const struct timespec *timeout, const sigset_t *sigmask);
MockActualCall& call_epoll_pwait2(int epfd, struct epoll_event *events, int n, const struct timespec *timeout, const sigset_t *sigmask) {
    return mock().actualCall("epoll_pwait2")
        .withParameter("epfd", plain(epfd))
        .withOutputParameter("events", output(events))
        .withParameter("n", plain(n))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("sigmask", bytes(sigmask), sigmask == nullptr ? 0 : size_of(sigmask));
}
WRAPPED(epoll_pwait2);
int __wrap_epoll_pwait2(int epfd, struct epoll_event *events, int n, const struct timespec *timeout, const sigset_t *sigmask) QUIET(epoll_pwait2) {
    if (is_mocked("epoll_pwait2")) {
        return answer<int>(call_epoll_pwait2(epfd, events, n, timeout, sigmask));
    }
    return __real_epoll_pwait2(epfd, events, n, timeout, sigmask);
}
#endif

// int epoll_wait(int epfd, struct epoll_event events[n], int n, int timeout);
MockActualCall& call_epoll_wait(int epfd, struct epoll_event *events, int n, int timeout) {
    return mock().actualCall("epoll_wait")
        .withParameter("epfd", plain(epfd))
        .withOutputParameter("events", output(events))
        .withParameter("n", plain(n))
        .withParameter("timeout", plain(timeout));
}
WRAPPED(epoll_wait);
int __wrap_epoll_wait(int epfd, struct epoll_event *events, int n, int timeout) QUIET(epoll_wait) {
    if (is_mocked("epoll_wait")) {
        return answer<int>(call_epoll_wait(epfd, events, n, timeout));
    }
    return __real_epoll_wait(epfd, events, n, timeout);
}

// int eventfd(unsigned int initval, int flags);
MockActualCall& call_eventfd(unsigned int initval, int flags) {
    return mock().actualCall("eventfd")
        .withParameter("initval", plain(initval))
        .withParameter("flags", plain(flags));
}
WRAPPED(eventfd);
int __wrap_eventfd(unsigned int initval, int flags) QUIET(eventfd) {
    if (is_mocked("eventfd")) {
        return answer<int>(call_eventfd(initval, flags));
    }
    return __real_eventfd(initval, flags);
}

// int execve(const char *path, char *const argv[], char *const envp[]);
MockActualCall& call_execve(const char *path, char *const *argv, char *const *envp) {
    return mock().actualCall("execve")
        .withParameter("path", path)
        .withParameterOfType("char *const []", "argv", argv)
        .withParameterOfType("char *const []", "envp", envp);
}
WRAPPED(execve);
int __wrap_execve(const char *path, char *const *argv, char *const *envp) QUIET(execve) {
    if (is_mocked("execve")) {
        return answer<int>(call_execve(path, argv, envp));
    }
    return __real_execve(path, argv, envp);
}

#if __GLIBC_PREREQ(2, 34)
// int execveat(int dirfd, const char *path, char *const argv[], char *const envp[], int flags);
MockActualCall& call_execveat(int dirfd, const char *path, char *const *argv, char *const *envp, int flags) {
    return mock().actualCall("execveat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameterOfType("char *const []", "argv", argv)
        .withParameterOfType("char *const []", "envp", envp)
        .withParameter("flags", plain(flags));
}
WRAPPED(execveat);
int __wrap_execveat(int dirfd, const char *path, char *const *argv, char *const *envp, int flags) QUIET(execveat) {
    if (is_mocked("execveat")) {
        return answer<int>(call_execveat(dirfd, path, argv, envp, flags));
    }
    return __real_execveat(dirfd, path, argv, envp, flags);
}
#endif

// int faccessat(int dirfd, const char *path, int mode, int flags);
MockActualCall& call_faccessat(int dirfd, const char *path, int mode, int flags) {
    return mock().actualCall("faccessat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("flags", plain(flags));
}
WRAPPED(faccessat);
int __wrap_faccessat(int dirfd, const char *path, int mode, int flags) QUIET(faccessat) {
    if (is_mocked("faccessat")) {
        return answer<int>(call_faccessat(dirfd, path, mode, flags));
    }
    return __real_faccessat(dirfd, path, mode, flags);
}

// int fallocate(int fd, int mode, off_t offset, off_t size);
MockActualCall& call_fallocate(int fd, int mode, off_t offset, off_t size) {
    return mock().actualCall("fallocate")
        .withParameter("fd", plain(fd))
        .withParameter("mode", plain(mode))
        .withParameter("offset", plain(offset))
        .withParameter("size", plain(size));
}
WRAPPED(fallocate);
int __wrap_fallocate(int fd, int mode, off_t offset, off_t size) QUIET(fallocate) {
    if (is_mocked("fallocate")) {
        return answer<int>(call_fallocate(fd, mode, offset, size));
    }
    return __real_fallocate(fd, mode, offset, size);
}

// int fanotify_init(unsigned int flags, unsigned int event_f_flags);
MockActualCall& call_fanotify_init(unsigned int flags, unsigned int event_f_flags) {
    return mock().actualCall("fanotify_init")
        .withParameter("flags", plain(flags))
        .withParameter("event_f_flags", plain(event_f_flags));
}
WRAPPED(fanotify_init);
int __wrap_fanotify_init(unsigned int flags, unsigned int event_f_flags) QUIET(fanotify_init) {
    if (is_mocked("fanotify_init")) {
        return answer<int>(call_fanotify_init(flags, event_f_flags));
    }
    return __real_fanotify_init(flags, event_f_flags);
}

// int fanotify_mark(int fanotify_fd, unsigned int flags, uint64_t mask, int dirfd, const char *path);
MockActualCall& call_fanotify_mark(int fanotify_fd, unsigned int flags, uint64_t mask, int dirfd, const char *path) {
    return mock().actualCall("fanotify_mark")
        .withParameter("fanotify_fd", plain(fanotify_fd))
        .withParameter("flags", plain(flags))
        .withParameter("mask", plain(mask))
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path);
}
WRAPPED(fanotify_mark);
int __wrap_fanotify_mark(int fanotify_fd, unsigned int flags, uint64_t mask, int dirfd, const char *path) QUIET(fanotify_mark) {
    if (is_mocked("fanotify_mark")) {
        return answer<int>(call_fanotify_mark(fanotify_fd, flags, mask, dirfd, path));
    }
    return __real_fanotify_mark(fanotify_fd, flags, mask, dirfd, path);
}

// int fchdir(int fd);
MockActualCall& call_fchdir(int fd) {
    return mock().actualCall("fchdir")
        .withParameter("fd", plain(fd));
}
WRAPPED(fchdir);
int __wrap_fchdir(int fd) QUIET(fchdir) {
    if (is_mocked("fchdir")) {
        return answer<int>(call_fchdir(fd));
    }
    return __real_fchdir(fd);
}

// int fchmod(int fd, mode_t mode);
MockActualCall& call_fchmod(int fd, mode_t mode) {
    return mock().actualCall("fchmod")
        .withParameter("fd", plain(fd))
        .withParameter("mode", plain(mode));
}
WRAPPED(fchmod);
int __wrap_fchmod(int fd, mode_t mode) QUIET(fchmod) {
    if (is_mocked("fchmod")) {
        return answer<int>(call_fchmod(fd, mode));
    }
    return __real_fchmod(fd, mode);
}

// int fchmodat(int dirfd, const char *path, mode_t mode, int flags);
MockActualCall& call_fchmodat(int dirfd, const char *path, mode_t mode, int flags) {
    return mock().actualCall("fchmodat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("flags", plain(flags));
}
WRAPPED(fchmodat);
int __wrap_fchmodat(int dirfd, const char *path, mode_t mode, int flags) QUIET(fchmodat) {
    if (is_mocked("fchmodat")) {
        return answer<int>(call_fchmodat(dirfd, path, mode, flags));
    }
    return __real_fchmodat(dirfd, path, mode, flags);
}

// int fchown(int fd, uid_t owner, gid_t group);
MockActualCall& call_fchown(int fd, uid_t owner, gid_t group) {
    return mock().actualCall("fchown")
        .withParameter("fd", plain(fd))
        .withParameter("owner", plain(owner))
        .withParameter("group", plain(group));
}
WRAPPED(fchown);
int __wrap_fchown(int fd, uid_t owner, gid_t group) QUIET(fchown) {
    if (is_mocked("fchown")) {
        return answer<int>(call_fchown(fd, owner, group));
    }
    return __real_fchown(fd, owner, group);
}

// int fchownat(int dirfd, const char *path, uid_t owner, gid_t group, int flags);
MockActualCall& call_fchownat(int dirfd, const char *path, uid_t owner, gid_t group, int flags) {
    return mock().actualCall("fchownat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("owner", plain(owner))
        .withParameter("group", plain(group))
        .withParameter("flags", plain(flags));
}
WRAPPED(fchownat);
int __wrap_fchownat(int dirfd, const char *path, uid_t owner, gid_t group, int flags) QUIET(fchownat) {
    if (is_mocked("fchownat")) {
        return answer<int>(call_fchownat(dirfd, path, owner, group, flags));
    }
    return __real_fchownat(dirfd, path, owner, group, flags);
}

// int fdatasync(int fd);
MockActualCall& call_fdatasync(int fd) {
    return mock().actualCall("fdatasync")
        .withParameter("fd", plain(fd));
}
WRAPPED(fdatasync);
int __wrap_fdatasync(int fd) QUIET(fdatasync) {
    if (is_mocked("fdatasync")) {
        return answer<int>(call_fdatasync(fd));
    }
    return __real_fdatasync(fd);
}

// int fexecve(int fd, char *const argv[], char *const envp[]);
MockActualCall& call_fexecve(int fd, char *const *argv, char *const *envp) {
    return mock().actualCall("fexecve")
        .withParameter("fd", plain(fd))
        .withParameterOfType("char *const []", "argv", argv)
        .withParameterOfType("char *const []", "envp", envp);
}
WRAPPED(fexecve);
int __wrap_fexecve(int fd, char *const *argv, char *const *envp) QUIET(fexecve) {
    if (is_mocked("fexecve")) {
        return answer<int>(call_fexecve(fd, argv, envp));
    }
    return __real_fexecve(fd, argv, envp);
}

// ssize_t fgetxattr(int fd, const char *name, void value[size], size_t size);
MockActualCall& call_fgetxattr(int fd, const char *name, void *value, size_t size) {
    return mock().actualCall("fgetxattr")
        .withParameter("fd", plain(fd))
        .withParameter("name", name)
        .withOutputParameter("value", output(value))
        .withParameter("size", plain(size));
}
WRAPPED(fgetxattr);
ssize_t __wrap_fgetxattr(int fd, const char *name, void *value, size_t size) QUIET(fgetxattr) {
    if (is_mocked("fgetxattr")) {
        return answer<ssize_t>(call_fgetxattr(fd, name, value, size));
    }
    return __real_fgetxattr(fd, name, value, size);
}

// ssize_t flistxattr(int fd, char *list, size_t size);
MockActualCall& call_flistxattr(int fd, char *list, size_t size) {
    return mock().actualCall("flistxattr")
        .withParameter("fd", plain(fd))
        .withOutputParameter("list", output(list))
        .withParameter("size", plain(size));
}
WRAPPED(flistxattr);
ssize_t __wrap_flistxattr(int fd, char *list, size_t size) QUIET(flistxattr) {
    if (is_mocked("flistxattr")) {
        return answer<ssize_t>(call_flistxattr(fd, list, size));
    }
    return __real_flistxattr(fd, list, size);
}

// int flock(int fd, int op);
MockActualCall& call_flock(int fd, int op) {
    return mock().actualCall("flock")
        .withParameter("fd", plain(fd))
        .withParameter("op", plain(op));
}
WRAPPED(flock);
int __wrap_flock(int fd, int op) QUIET(flock) {
    if (is_mocked("flock")) {
        return answer<int>(call_flock(fd, op));
    }
    return __real_flock(fd, op);
}

// pid_t fork(void);
MockActualCall& call_fork() {
    return mock().actualCall("fork");
}
WRAPPED(fork);
pid_t __wrap_fork() QUIET(fork) {
    if (is_mocked("fork")) {
        return answer<pid_t>(call_fork());
    }
    return __real_fork();
}

// int fremovexattr(int fd, const char *name);
MockActualCall& call_fremovexattr(int fd, const char *name) {
    return mock().actualCall("fremovexattr")
        .withParameter("fd", plain(fd))
        .withParameter("name", name);
}
WRAPPED(fremovexattr);
int __wrap_fremovexattr(int fd, const char *name) QUIET(fremovexattr) {
    if (is_mocked("fremovexattr")) {
        return answer<int>(call_fremovexattr(fd, name));
    }
    return __real_fremovexattr(fd, name);
}

#if __GLIBC_PREREQ(2, 36)
// int fsconfig(int fd, unsigned int cmd, const char *key, const void *value, int aux);
MockActualCall& call_fsconfig(int fd, unsigned int cmd, const char *key, const void *value, int aux) {
    return mock().actualCall("fsconfig")
        .withParameter("fd", plain(fd))
        .withParameter("cmd", plain(cmd))
        .withParameter("key", key)
        .withParameter("value", address(value))
        .withParameter("aux", plain(aux));
}
WRAPPED(fsconfig);
int __wrap_fsconfig(int fd, unsigned int cmd, const char *key, const void *value, int aux) QUIET(fsconfig) {
    if (is_mocked("fsconfig")) {
        return answer<int>(call_fsconfig(fd, cmd, key, value, aux));
    }
    return __real_fsconfig(fd, cmd, key, value, aux);
}
#endif

// int fsetxattr(int fd, const char *name, const void value[size], size_t size, int flags);
MockActualCall& call_fsetxattr(int fd, const char *name, const void *value, size_t size, int flags) {
    return mock().actualCall("fsetxattr")
        .withParameter("fd", plain(fd))
        .withParameter("name", name)
        .withParameter("value", bytes(value), value == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(fsetxattr);
int __wrap_fsetxattr(int fd, const char *name, const void *value, size_t size, int flags) QUIET(fsetxattr) {
    if (is_mocked("fsetxattr")) {
        return answer<int>(call_fsetxattr(fd, name, value, size, flags));
    }
    return __real_fsetxattr(fd, name, value, size, flags);
}

#if __GLIBC_PREREQ(2, 36)
// int fsmount(int fsfd, unsigned int flags, unsigned int attr_flags);
MockActualCall& call_fsmount(int fsfd, unsigned int flags, unsigned int attr_flags) {
    return mock().actualCall("fsmount")
        .withParameter("fsfd", plain(fsfd))
        .withParameter("flags", plain(flags))
        .withParameter("attr_flags", plain(attr_flags));
}
WRAPPED(fsmount);
int __wrap_fsmount(int fsfd, unsigned int flags, unsigned int attr_flags) QUIET(fsmount) {
    if (is_mocked("fsmount")) {
        return answer<int>(call_fsmount(fsfd, flags, attr_flags));
    }
    return __real_fsmount(fsfd, flags, attr_flags);
}
#endif

#if __GLIBC_PREREQ(2, 36)
// int fsopen(const char *fsname, unsigned int flags);
MockActualCall& call_fsopen(const char *fsname, unsigned int flags) {
    return mock().actualCall("fsopen")
        .withParameter("fsname", fsname)
        .withParameter("flags", plain(flags));
}
WRAPPED(fsopen);
int __wrap_fsopen(const char *fsname, unsigned int flags) QUIET(fsopen) {
    if (is_mocked("fsopen")) {
        return answer<int>(call_fsopen(fsname, flags));
    }
    return __real_fsopen(fsname, flags);
}
#endif

#if __GLIBC_PREREQ(2, 36)
// int fspick(int dirfd, const char *path, unsigned int flags);
MockActualCall& call_fspick(int dirfd, const char *path, unsigned int flags) {
    return mock().actualCall("fspick")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags));
}
WRAPPED(fspick);
int __wrap_fspick(int dirfd, const char *path, unsigned int flags) QUIET(fspick) {
    if (is_mocked("fspick")) {
        return answer<int>(call_fspick(dirfd, path, flags));
    }
    return __real_fspick(dirfd, path, flags);
}
#endif

#if __GLIBC_PREREQ(2, 33)
// int fstat(int fd, struct stat *statbuf);
MockActualCall& call_fstat(int fd, struct stat *statbuf) {
    return mock().actualCall("fstat")
        .withParameter("fd", plain(fd))
        .withOutputParameter("statbuf", output(statbuf));
}
WRAPPED(fstat);
int __wrap_fstat(int fd, struct stat *statbuf) QUIET(fstat) {
    if (is_mocked("fstat")) {
        return answer<int>(call_fstat(fd, statbuf));
    }
    return __real_fstat(fd, statbuf);
}
#endif

#if __GLIBC_PREREQ(2, 33)
// int fstatat(int dirfd, const char *path, struct stat *statbuf, int flags);
MockActualCall& call_fstatat(int dirfd, const char *path, struct stat *statbuf, int flags) {
    return mock().actualCall("fstatat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withOutputParameter("statbuf", output(statbuf))
        .withParameter("flags", plain(flags));
}
WRAPPED(fstatat);
int __wrap_fstatat(int dirfd, const char *path, struct stat *statbuf, int flags) QUIET(fstatat) {
    if (is_mocked("fstatat")) {
        return answer<int>(call_fstatat(dirfd, path, statbuf, flags));
    }
    return __real_fstatat(dirfd, path, statbuf, flags);
}
#endif

// int fstatfs(int fd, struct statfs *buf);
MockActualCall& call_fstatfs(int fd, struct statfs *buf) {
    return mock().actualCall("fstatfs")
        .withParameter("fd", plain(fd))
        .withOutputParameter("buf", output(buf));
}
WRAPPED(fstatfs);
int __wrap_fstatfs(int fd, struct statfs *buf) QUIET(fstatfs) {
    if (is_mocked("fstatfs")) {
        return answer<int>(call_fstatfs(fd, buf));
    }
    return __real_fstatfs(fd, buf);
}

// int fsync(int fd);
MockActualCall& call_fsync(int fd) {
    return mock().actualCall("fsync")
        .withParameter("fd", plain(fd));
}
WRAPPED(fsync);
int __wrap_fsync(int fd) QUIET(fsync) {
    if (is_mocked("fsync")) {
        return answer<int>(call_fsync(fd));
    }
    return __real_fsync(fd);
}

// int ftruncate(int fd, off_t length);
MockActualCall& call_ftruncate(int fd, off_t length) {
    return mock().actualCall("ftruncate")
        .withParameter("fd", plain(fd))
        .withParameter("length", plain(length));
}
WRAPPED(ftruncate);
int __wrap_ftruncate(int fd, off_t length) QUIET(ftruncate) {
    if (is_mocked("ftruncate")) {
        return answer<int>(call_ftruncate(fd, length));
    }
    return __real_ftruncate(fd, length);
}

// int futimens(int fd, const struct timespec times[2]);
MockActualCall& call_futimens(int fd, const struct timespec *times) {
    return mock().actualCall("futimens")
        .withParameter("fd", plain(fd))
        .withParameter("times", bytes(times), times == nullptr ? 0 : 2 * sizeof(*times));
}
WRAPPED(futimens);
int __wrap_futimens(int fd, const struct timespec *times) QUIET(futimens) {
    if (is_mocked("futimens")) {
        return answer<int>(call_futimens(fd, times));
    }
    return __real_futimens(fd, times);
}

// int futimesat(int dirfd, const char *path, const struct timeval times[2]);
MockActualCall& call_futimesat(int dirfd, const char *path, const struct timeval *times) {
    return mock().actualCall("futimesat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("times", bytes(times), times == nullptr ? 0 : 2 * sizeof(*times));
}
WRAPPED(futimesat);
int __wrap_futimesat(int dirfd, const char *path, const struct timeval *times) QUIET(futimesat) {
    if (is_mocked("futimesat")) {
        return answer<int>(call_futimesat(dirfd, path, times));
    }
    return __real_futimesat(dirfd, path, times);
}

// int getcpu(unsigned int *cpu, unsigned int *node);
MockActualCall& call_getcpu(unsigned int *cpu, unsigned int *node) {
    return mock().actualCall("getcpu")
        .withOutputParameter("cpu", output(cpu))
        .withOutputParameter("node", output(node));
}
WRAPPED(getcpu);
int __wrap_getcpu(unsigned int *cpu, unsigned int *node) QUIET(getcpu) {
    if (is_mocked("getcpu")) {
        return answer<int>(call_getcpu(cpu, node));
    }
    return __real_getcpu(cpu, node);
}

// char *getcwd(char buf[size], size_t size);
MockActualCall& call_getcwd(char *buf, size_t size) {
    return mock().actualCall("getcwd")
        .withOutputParameter("buf", output(buf))
        .withParameter("size", plain(size));
}
WRAPPED(getcwd);
char *__wrap_getcwd(char *buf, size_t size) QUIET(getcwd) {
    if (is_mocked("getcwd")) {
        return answer<char *, nullptr>(call_getcwd(buf, size));
    }
    return __real_getcwd(buf, size);
}

#if __GLIBC_PREREQ(2, 30)
// ssize_t getdents64(int fd, void dirp[count], size_t count);
MockActualCall& call_getdents64(int fd, void *dirp, size_t count) {
    return mock().actualCall("getdents64")
        .withParameter("fd", plain(fd))
        .withOutputParameter("dirp", output(dirp))
        .withParameter("count", plain(count));
}
WRAPPED(getdents64);
ssize_t __wrap_getdents64(int fd, void *dirp, size_t count) QUIET(getdents64) {
    if (is_mocked("getdents64")) {
        return answer<ssize_t>(call_getdents64(fd, dirp, count));
    }
    return __real_getdents64(fd, dirp, count);
}
#endif

// int getdomainname(char name[size], size_t size);
MockActualCall& call_getdomainname(char *name, size_t size) {
    return mock().actualCall("getdomainname")
        .withOutputParameter("name", output(name))
        .withParameter("size", plain(size));
}
WRAPPED(getdomainname);
int __wrap_getdomainname(char *name, size_t size) QUIET(getdomainname) {
    if (is_mocked("getdomainname")) {
        return answer<int>(call_getdomainname(name, size));
    }
    return __real_getdomainname(name, size);
}

// gid_t getegid(void);
MockActualCall& call_getegid() {
    return mock().actualCall("getegid");
}
WRAPPED(getegid);
gid_t __wrap_getegid() QUIET(getegid) {
    if (is_mocked("getegid")) {
        return answer<gid_t>(call_getegid());
    }
    return __real_getegid();
}

// uid_t geteuid(void);
MockActualCall& call_geteuid() {
    return mock().actualCall("geteuid");
}
WRAPPED(geteuid);
uid_t __wrap_geteuid() QUIET(geteuid) {
    if (is_mocked("geteuid")) {
        return answer<uid_t>(call_geteuid());
    }
    return __real_geteuid();
}

// gid_t getgid(void);
MockActualCall& call_getgid() {
    return mock().actualCall("getgid");
}
WRAPPED(getgid);
gid_t __wrap_getgid() QUIET(getgid) {
    if (is_mocked("getgid")) {
        return answer<gid_t>(call_getgid());
    }
    return __real_getgid();
}

// int getgroups(int size, gid_t list[size]);
MockActualCall& call_getgroups(int size, gid_t *list) {
    return mock().actualCall("getgroups")
        .withParameter("size", plain(size))
        .withOutputParameter("list", output(list));
}
WRAPPED(getgroups);
int __wrap_getgroups(int size, gid_t *list) QUIET(getgroups) {
    if (is_mocked("getgroups")) {
        return answer<int>(call_getgroups(size, list));
    }
    return __real_getgroups(size, list);
}

// int gethostname(char *name, size_t size);
MockActualCall& call_gethostname(char *name, size_t size) {
    return mock().actualCall("gethostname")
        .withOutputParameter("name", output(name))
        .withParameter("size", plain(size));
}
WRAPPED(gethostname);
int __wrap_gethostname(char *name, size_t size) QUIET(gethostname) {
    if (is_mocked("gethostname")) {
        return answer<int>(call_gethostname(name, size));
    }
    return __real_gethostname(name, size);
}

// int getitimer(__itimer_which_t which, struct itimerval *curr_value);
MockActualCall& call_getitimer(__itimer_which_t which, struct itimerval *curr_value) {
    return mock().actualCall("getitimer")
        .withParameter("which", plain(which))
        .withOutputParameter("curr_value", output(curr_value));
}
WRAPPED(getitimer);
int __wrap_getitimer(__itimer_which_t which, struct itimerval *curr_value) QUIET(getitimer) {
    if (is_mocked("getitimer")) {
        return answer<int>(call_getitimer(which, curr_value));
    }
    return __real_getitimer(which, curr_value);
}

// int getpagesize(void);
MockActualCall& call_getpagesize() {
    return mock().actualCall("getpagesize");
}
WRAPPED(getpagesize);
int __wrap_getpagesize() QUIET(getpagesize) {
    if (is_mocked("getpagesize")) {
        return answer<int>(call_getpagesize());
    }
    return __real_getpagesize();
}

// int getpeername(int sockfd, struct sockaddr *addr, socklen_t *addrlen /* in, out */);
MockActualCall& call_getpeername(int sockfd, struct sockaddr *addr, socklen_t *addrlen) {
    return mock().actualCall("getpeername")
        .withParameter("sockfd", plain(sockfd))
        .withOutputParameter("addr", output(addr))
        .withParameter("addrlen", bytes(addrlen), addrlen == nullptr ? 0 : size_of(addrlen))
        .withOutputParameter("addrlen", output(addrlen));
}
WRAPPED(getpeername);
int __wrap_getpeername(int sockfd, struct sockaddr *addr, socklen_t *addrlen) QUIET(getpeername) {
    if (is_mocked("getpeername")) {
        return answer<int>(call_getpeername(sockfd, addr, addrlen));
    }
    return __real_getpeername(sockfd, addr, addrlen);
}

// pid_t getpgid(pid_t pid);
MockActualCall& call_getpgid(pid_t pid) {
    return mock().actualCall("getpgid")
        .withParameter("pid", plain(pid));
}
WRAPPED(getpgid);
pid_t __wrap_getpgid(pid_t pid) QUIET(getpgid) {
    if (is_mocked("getpgid")) {
        return answer<pid_t>(call_getpgid(pid));
    }
    return __real_getpgid(pid);
}

// pid_t getpgrp(void);
MockActualCall& call_getpgrp() {
    return mock().actualCall("getpgrp");
}
WRAPPED(getpgrp);
pid_t __wrap_getpgrp() QUIET(getpgrp) {
    if (is_mocked("getpgrp")) {
        return answer<pid_t>(call_getpgrp());
    }
    return __real_getpgrp();
}

// pid_t getpid(void);
MockActualCall& call_getpid() {
    return mock().actualCall("getpid");
}
WRAPPED(getpid);
pid_t __wrap_getpid() QUIET(getpid) {
    if (is_mocked("getpid")) {
        return answer<pid_t>(call_getpid());
    }
    return __real_getpid();
}

// pid_t getppid(void);
MockActualCall& call_getppid() {
    return mock().actualCall("getppid");
}
WRAPPED(getppid);
pid_t __wrap_getppid() QUIET(getppid) {
    if (is_mocked("getppid")) {
        return answer<pid_t>(call_getppid());
    }
    return __real_getppid();
}

// int getpriority(__priority_which_t which, id_t who);
MockActualCall& call_getpriority(__priority_which_t which, id_t who) {
    return mock().actualCall("getpriority")
        .withParameter("which", plain(which))
        .withParameter("who", plain(who));
}
WRAPPED(getpriority);
int __wrap_getpriority(__priority_which_t which, id_t who) QUIET(getpriority) {
    if (is_mocked("getpriority")) {
        return niceness(call_getpriority(which, who));
    }
    return __real_getpriority(which, who);
}

// ssize_t getrandom(void buf[size], size_t size, unsigned int flags);
MockActualCall& call_getrandom(void *buf, size_t size, unsigned int flags) {
    return mock().actualCall("getrandom")
        .withOutputParameter("buf", output(buf))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(getrandom);
ssize_t __wrap_getrandom(void *buf, size_t size, unsigned int flags) QUIET(getrandom) {
    if (is_mocked("getrandom")) {
        return answer<ssize_t>(call_getrandom(buf, size, flags));
    }
    return __real_getrandom(buf, size, flags);
}

// int getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid);
MockActualCall& call_getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid) {
    return mock().actualCall("getresgid")
        .withOutputParameter("rgid", output(rgid))
        .withOutputParameter("egid", output(egid))
        .withOutputParameter("sgid", output(sgid));
}
WRAPPED(getresgid);
int __wrap_getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid) QUIET(getresgid) {
    if (is_mocked("getresgid")) {
        return answer<int>(call_getresgid(rgid, egid, sgid));
    }
    return __real_getresgid(rgid, egid, sgid);
}

// int getresuid(uid_t *ruid, uid_t *euid, uid_t *suid);
MockActualCall& call_getresuid(uid_t *ruid, uid_t *euid, uid_t *suid) {
    return mock().actualCall("getresuid")
        .withOutputParameter("ruid", output(ruid))
        .withOutputParameter("euid", output(euid))
        .withOutputParameter("suid", output(suid));
}
WRAPPED(getresuid);
int __wrap_getresuid(uid_t *ruid, uid_t *euid, uid_t *suid) QUIET(getresuid) {
    if (is_mocked("getresuid")) {
        return answer<int>(call_getresuid(ruid, euid, suid));
    }
    return __real_getresuid(ruid, euid, suid);
}

// int getrlimit(__rlimit_resource_t resource, struct rlimit *rlim);
MockActualCall& call_getrlimit(__rlimit_resource_t resource, struct rlimit *rlim) {
    return mock().actualCall("getrlimit")
        .withParameter("resource", plain(resource))
        .withOutputParameter("rlim", output(rlim));
}
WRAPPED(getrlimit);
int __wrap_getrlimit(__rlimit_resource_t resource, struct rlimit *rlim) QUIET(getrlimit) {
    if (is_mocked("getrlimit")) {
        return answer<int>(call_getrlimit(resource, rlim));
    }
    return __real_getrlimit(resource, rlim);
}

// int getrusage(__rusage_who_t who, struct rusage *usage);
MockActualCall& call_getrusage(__rusage_who_t who, struct rusage *usage) {
    return mock().actualCall("getrusage")
        .withParameter("who", plain(who))
        .withOutputParameter("usage", output(usage));
}
WRAPPED(getrusage);
int __wrap_getrusage(__rusage_who_t who, struct rusage *usage) QUIET(getrusage) {
    if (is_mocked("getrusage")) {
        return answer<int>(call_getrusage(who, usage));
    }
    return __real_getrusage(who, usage);
}

// pid_t getsid(pid_t pid);
MockActualCall& call_getsid(pid_t pid) {
    return mock().actualCall("getsid")
        .withParameter("pid", plain(pid));
}
WRAPPED(getsid);
pid_t __wrap_getsid(pid_t pid) QUIET(getsid) {
    if (is_mocked("getsid")) {
        return answer<pid_t>(call_getsid(pid));
    }
    return __real_getsid(pid);
}

// int getsockname(int sockfd, struct sockaddr *addr, socklen_t *addrlen /* in, out */);
MockActualCall& call_getsockname(int sockfd, struct sockaddr *addr, socklen_t *addrlen) {
    return mock().actualCall("getsockname")
        .withParameter("sockfd", plain(sockfd))
        .withOutputParameter("addr", output(addr))
        .withParameter("addrlen", bytes(addrlen), addrlen == nullptr ? 0 : size_of(addrlen))
        .withOutputParameter("addrlen", output(addrlen));
}
WRAPPED(getsockname);
int __wrap_getsockname(int sockfd, struct sockaddr *addr, socklen_t *addrlen) QUIET(getsockname) {
    if (is_mocked("getsockname")) {
        return answer<int>(call_getsockname(sockfd, addr, addrlen));
    }
    return __real_getsockname(sockfd, addr, addrlen);
}

// int getsockopt(int sockfd, int level, int optname, void optval[*optlen], socklen_t *optlen /* in, out */);
MockActualCall& call_getsockopt(int sockfd, int level, int optname, void *optval, socklen_t *optlen) {
    return mock().actualCall("getsockopt")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("level", plain(level))
        .withParameter("optname", plain(optname))
        .withOutputParameter("optval", output(optval))
        .withParameter("optlen", bytes(optlen), optlen == nullptr ? 0 : size_of(optlen))
        .withOutputParameter("optlen", output(optlen));
}
WRAPPED(getsockopt);
int __wrap_getsockopt(int sockfd, int level, int optname, void *optval, socklen_t *optlen) QUIET(getsockopt) {
    if (is_mocked("getsockopt")) {
        return answer<int>(call_getsockopt(sockfd, level, optname, optval, optlen));
    }
    return __real_getsockopt(sockfd, level, optname, optval, optlen);
}

#if __GLIBC_PREREQ(2, 30)
// pid_t gettid(void);
MockActualCall& call_gettid() {
    return mock().actualCall("gettid");
}
WRAPPED(gettid);
pid_t __wrap_gettid() QUIET(gettid) {
    if (is_mocked("gettid")) {
        return answer<pid_t>(call_gettid());
    }
    return __real_gettid();
}
#endif

// int gettimeofday(struct timeval *tv, void *tz);
MockActualCall& call_gettimeofday(struct timeval *tv, void *tz) {
    return mock().actualCall("gettimeofday")
        .withOutputParameter("tv", output(tv))
        .withParameter("tz", address(tz));
}
WRAPPED(gettimeofday);
int __wrap_gettimeofday(struct timeval *tv, void *tz) QUIET(gettimeofday) {
    if (is_mocked("gettimeofday")) {
        return answer<int>(call_gettimeofday(tv, tz));
    }
    return __real_gettimeofday(tv, tz);
}

// uid_t getuid(void);
MockActualCall& call_getuid() {
    return mock().actualCall("getuid");
}
WRAPPED(getuid);
uid_t __wrap_getuid() QUIET(getuid) {
    if (is_mocked("getuid")) {
        return answer<uid_t>(call_getuid());
    }
    return __real_getuid();
}

// ssize_t getxattr(const char *path, const char *name, void value[size], size_t size);
MockActualCall& call_getxattr(const char *path, const char *name, void *value, size_t size) {
    return mock().actualCall("getxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withOutputParameter("value", output(value))
        .withParameter("size", plain(size));
}
WRAPPED(getxattr);
ssize_t __wrap_getxattr(const char *path, const char *name, void *value, size_t size) QUIET(getxattr) {
    if (is_mocked("getxattr")) {
        return answer<ssize_t>(call_getxattr(path, name, value, size));
    }
    return __real_getxattr(path, name, value, size);
}

// int inotify_add_watch(int fd, const char *path, uint32_t mask);
MockActualCall& call_inotify_add_watch(int fd, const char *path, uint32_t mask) {
    return mock().actualCall("inotify_add_watch")
        .withParameter("fd", plain(fd))
        .withParameter("path", path)
        .withParameter("mask", plain(mask));
}
WRAPPED(inotify_add_watch);
int __wrap_inotify_add_watch(int fd, const char *path, uint32_t mask) QUIET(inotify_add_watch) {
    if (is_mocked("inotify_add_watch")) {
        return answer<int>(call_inotify_add_watch(fd, path, mask));
    }
    return __real_inotify_add_watch(fd, path, mask);
}

// int inotify_init(void);
MockActualCall& call_inotify_init() {
    return mock().actualCall("inotify_init");
}
WRAPPED(inotify_init);
int __wrap_inotify_init() QUIET(inotify_init) {
    if (is_mocked("inotify_init")) {
        return answer<int>(call_inotify_init());
    }
    return __real_inotify_init();
}

// int inotify_init1(int flags);
MockActualCall& call_inotify_init1(int flags) {
    return mock().actualCall("inotify_init1")
        .withParameter("flags", plain(flags));
}
WRAPPED(inotify_init1);
int __wrap_inotify_init1(int flags) QUIET(inotify_init1) {
    if (is_mocked("inotify_init1")) {
        return answer<int>(call_inotify_init1(flags));
    }
    return __real_inotify_init1(flags);
}

// int inotify_rm_watch(int fd, int wd);
MockActualCall& call_inotify_rm_watch(int fd, int wd) {
    return mock().actualCall("inotify_rm_watch")
        .withParameter("fd", plain(fd))
        .withParameter("wd", plain(wd));
}
WRAPPED(inotify_rm_watch);
int __wrap_inotify_rm_watch(int fd, int wd) QUIET(inotify_rm_watch) {
    if (is_mocked("inotify_rm_watch")) {
        return answer<int>(call_inotify_rm_watch(fd, wd));
    }
    return __real_inotify_rm_watch(fd, wd);
}

// int ioperm(unsigned long from, unsigned long num, int turn_on);
MockActualCall& call_ioperm(unsigned long from, unsigned long num, int turn_on) {
    return mock().actualCall("ioperm")
        .withParameter("from", plain(from))
        .withParameter("num", plain(num))
        .withParameter("turn_on", plain(turn_on));
}
WRAPPED(ioperm);
int __wrap_ioperm(unsigned long from, unsigned long num, int turn_on) QUIET(ioperm) {
    if (is_mocked("ioperm")) {
        return answer<int>(call_ioperm(from, num, turn_on));
    }
    return __real_ioperm(from, num, turn_on);
}

// int iopl(int level);
MockActualCall& call_iopl(int level) {
    return mock().actualCall("iopl")
        .withParameter("level", plain(level));
}
WRAPPED(iopl);
int __wrap_iopl(int level) QUIET(iopl) {
    if (is_mocked("iopl")) {
        return answer<int>(call_iopl(level));
    }
    return __real_iopl(level);
}

// int kill(pid_t pid, int sig);
MockActualCall& call_kill(pid_t pid, int sig) {
    return mock().actualCall("kill")
        .withParameter("pid", plain(pid))
        .withParameter("sig", plain(sig));
}
WRAPPED(kill);
int __wrap_kill(pid_t pid, int sig) QUIET(kill) {
    if (is_mocked("kill")) {
        return answer<int>(call_kill(pid, sig));
    }
    return __real_kill(pid, sig);
}

// int klogctl(int type, char *bufp, int size);
MockActualCall& call_klogctl(int type, char *bufp, int size) {
    return mock().actualCall("klogctl")
        .withParameter("type", plain(type))
        .withOutputParameter("bufp", output(bufp))
        .withParameter("size", plain(size));
}
WRAPPED(klogctl);
int __wrap_klogctl(int type, char *bufp, int size) QUIET(klogctl) {
    if (is_mocked("klogctl")) {
        return answer<int>(call_klogctl(type, bufp, size));
    }
    return __real_klogctl(type, bufp, size);
}

// int lchown(const char *path, uid_t owner, gid_t group);
MockActualCall& call_lchown(const char *path, uid_t owner, gid_t group) {
    return mock().actualCall("lchown")
        .withParameter("path", path)
        .withParameter("owner", plain(owner))
        .withParameter("group", plain(group));
}
WRAPPED(lchown);
int __wrap_lchown(const char *path, uid_t owner, gid_t group) QUIET(lchown) {
    if (is_mocked("lchown")) {
        return answer<int>(call_lchown(path, owner, group));
    }
    return __real_lchown(path, owner, group);
}

// ssize_t lgetxattr(const char *path, const char *name, void value[size], size_t size);
MockActualCall& call_lgetxattr(const char *path, const char *name, void *value, size_t size) {
    return mock().actualCall("lgetxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withOutputParameter("value", output(value))
        .withParameter("size", plain(size));
}
WRAPPED(lgetxattr);
ssize_t __wrap_lgetxattr(const char *path, const char *name, void *value, size_t size) QUIET(lgetxattr) {
    if (is_mocked("lgetxattr")) {
        return answer<ssize_t>(call_lgetxattr(path, name, value, size));
    }
    return __real_lgetxattr(path, name, value, size);
}

// int link(const char *oldpath, const char *newpath);
MockActualCall& call_link(const char *oldpath, const char *newpath) {
    return mock().actualCall("link")
        .withParameter("oldpath", oldpath)
        .withParameter("newpath", newpath);
}
WRAPPED(link);
int __wrap_link(const char *oldpath, const char *newpath) QUIET(link) {
    if (is_mocked("link")) {
        return answer<int>(call_link(oldpath, newpath));
    }
    return __real_link(oldpath, newpath);
}

// int linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, int flags);
MockActualCall& call_linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, int flags) {
    return mock().actualCall("linkat")
        .withParameter("olddirfd", plain(olddirfd))
        .withParameter("oldpath", oldpath)
        .withParameter("newdirfd", plain(newdirfd))
        .withParameter("newpath", newpath)
        .withParameter("flags", plain(flags));
}
WRAPPED(linkat);
int __wrap_linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, int flags) QUIET(linkat) {
    if (is_mocked("linkat")) {
        return answer<int>(call_linkat(olddirfd, oldpath, newdirfd, newpath, flags));
    }
    return __real_linkat(olddirfd, oldpath, newdirfd, newpath, flags);
}

// int listen(int sockfd, int backlog);
MockActualCall& call_listen(int sockfd, int backlog) {
    return mock().actualCall("listen")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("backlog", plain(backlog));
}
WRAPPED(listen);
int __wrap_listen(int sockfd, int backlog) QUIET(listen) {
    if (is_mocked("listen")) {
        return answer<int>(call_listen(sockfd, backlog));
    }
    return __real_listen(sockfd, backlog);
}

// ssize_t listxattr(const char *path, char *list, size_t size);
MockActualCall& call_listxattr(const char *path, char *list, size_t size) {
    return mock().actualCall("listxattr")
        .withParameter("path", path)
        .withOutputParameter("list", output(list))
        .withParameter("size", plain(size));
}
WRAPPED(listxattr);
ssize_t __wrap_listxattr(const char *path, char *list, size_t size) QUIET(listxattr) {
    if (is_mocked("listxattr")) {
        return answer<ssize_t>(call_listxattr(path, list, size));
    }
    return __real_listxattr(path, list, size);
}

// ssize_t llistxattr(const char *path, char *list, size_t size);
MockActualCall& call_llistxattr(const char *path, char *list, size_t size) {
    return mock().actualCall("llistxattr")
        .withParameter("path", path)
        .withOutputParameter("list", output(list))
        .withParameter("size", plain(size));
}
WRAPPED(llistxattr);
ssize_t __wrap_llistxattr(const char *path, char *list, size_t size) QUIET(llistxattr) {
    if (is_mocked("llistxattr")) {
        return answer<ssize_t>(call_llistxattr(path, list, size));
    }
    return __real_llistxattr(path, list, size);
}

// int lremovexattr(const char *path, const char *name);
MockActualCall& call_lremovexattr(const char *path, const char *name) {
    return mock().actualCall("lremovexattr")
        .withParameter("path", path)
        .withParameter("name", name);
}
WRAPPED(lremovexattr);
int __wrap_lremovexattr(const char *path, const char *name) QUIET(lremovexattr) {
    if (is_mocked("lremovexattr")) {
        return answer<int>(call_lremovexattr(path, name));
    }
    return __real_lremovexattr(path, name);
}

// off_t lseek(int fd, off_t offset, int whence);
MockActualCall& call_lseek(int fd, off_t offset, int whence) {
    return mock().actualCall("lseek")
        .withParameter("fd", plain(fd))
        .withParameter("offset", plain(offset))
        .withParameter("whence", plain(whence));
}
WRAPPED(lseek);
off_t __wrap_lseek(int fd, off_t offset, int whence) QUIET(lseek) {
    if (is_mocked("lseek")) {
        return answer<off_t>(call_lseek(fd, offset, whence));
    }
    return __real_lseek(fd, offset, whence);
}

// int lsetxattr(const char *path, const char *name, const void value[size], size_t size, int flags);
MockActualCall& call_lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) {
    return mock().actualCall("lsetxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withParameter("value", bytes(value), value == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(lsetxattr);
int __wrap_lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) QUIET(lsetxattr) {
    if (is_mocked("lsetxattr")) {
        return answer<int>(call_lsetxattr(path, name, value, size, flags));
    }
    return __real_lsetxattr(path, name, value, size, flags);
}

#if __GLIBC_PREREQ(2, 33)
// int lstat(const char *path, struct stat *statbuf);
MockActualCall& call_lstat(const char *path, struct stat *statbuf) {
    return mock().actualCall("lstat")
        .withParameter("path", path)
        .withOutputParameter("statbuf", output(statbuf));
}
WRAPPED(lstat);
int __wrap_lstat(const char *path, struct stat *statbuf) QUIET(lstat) {
    if (is_mocked("lstat")) {
        return answer<int>(call_lstat(path, statbuf));
    }
    return __real_lstat(path, statbuf);
}
#endif

// int madvise(void *addr, size_t size, int advice);
MockActualCall& call_madvise(void *addr, size_t size, int advice) {
    return mock().actualCall("madvise")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size))
        .withParameter("advice", plain(advice));
}
WRAPPED(madvise);
int __wrap_madvise(void *addr, size_t size, int advice) QUIET(madvise) {
    if (is_mocked("madvise")) {
        return answer<int>(call_madvise(addr, size, advice));
    }
    return __real_madvise(addr, size, advice);
}

// int memfd_create(const char *name, unsigned int flags);
MockActualCall& call_memfd_create(const char *name, unsigned int flags) {
    return mock().actualCall("memfd_create")
        .withParameter("name", name)
        .withParameter("flags", plain(flags));
}
WRAPPED(memfd_create);
int __wrap_memfd_create(const char *name, unsigned int flags) QUIET(memfd_create) {
    if (is_mocked("memfd_create")) {
        return answer<int>(call_memfd_create(name, flags));
    }
    return __real_memfd_create(name, flags);
}

// int mincore(void *addr, size_t length, unsigned char *vec);
MockActualCall& call_mincore(void *addr, size_t length, unsigned char *vec) {
    return mock().actualCall("mincore")
        .withParameter("addr", address(addr))
        .withParameter("length", plain(length))
        .withOutputParameter("vec", output(vec));
}
WRAPPED(mincore);
int __wrap_mincore(void *addr, size_t length, unsigned char *vec) QUIET(mincore) {
    if (is_mocked("mincore")) {
        return answer<int>(call_mincore(addr, length, vec));
    }
    return __real_mincore(addr, length, vec);
}

// int mkdir(const char *path, mode_t mode);
MockActualCall& call_mkdir(const char *path, mode_t mode) {
    return mock().actualCall("mkdir")
        .withParameter("path", path)
        .withParameter("mode", plain(mode));
}
WRAPPED(mkdir);
int __wrap_mkdir(const char *path, mode_t mode) QUIET(mkdir) {
    if (is_mocked("mkdir")) {
        return answer<int>(call_mkdir(path, mode));
    }
    return __real_mkdir(path, mode);
}

// int mkdirat(int dirfd, const char *path, mode_t mode);
MockActualCall& call_mkdirat(int dirfd, const char *path, mode_t mode) {
    return mock().actualCall("mkdirat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("mode", plain(mode));
}
WRAPPED(mkdirat);
int __wrap_mkdirat(int dirfd, const char *path, mode_t mode) QUIET(mkdirat) {
    if (is_mocked("mkdirat")) {
        return answer<int>(call_mkdirat(dirfd, path, mode));
    }
    return __real_mkdirat(dirfd, path, mode);
}

#if __GLIBC_PREREQ(2, 33)
// int mknod(const char *path, mode_t mode, dev_t dev);
MockActualCall& call_mknod(const char *path, mode_t mode, dev_t dev) {
    return mock().actualCall("mknod")
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("dev", plain(dev));
}
WRAPPED(mknod);
int __wrap_mknod(const char *path, mode_t mode, dev_t dev) QUIET(mknod) {
    if (is_mocked("mknod")) {
        return answer<int>(call_mknod(path, mode, dev));
    }
    return __real_mknod(path, mode, dev);
}
#endif

#if __GLIBC_PREREQ(2, 33)
// int mknodat(int dirfd, const char *path, mode_t mode, dev_t dev);
MockActualCall& call_mknodat(int dirfd, const char *path, mode_t mode, dev_t dev) {
    return mock().actualCall("mknodat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("dev", plain(dev));
}
WRAPPED(mknodat);
int __wrap_mknodat(int dirfd, const char *path, mode_t mode, dev_t dev) QUIET(mknodat) {
    if (is_mocked("mknodat")) {
        return answer<int>(call_mknodat(dirfd, path, mode, dev));
    }
    return __real_mknodat(dirfd, path, mode, dev);
}
#endif

// int mlock(const void *addr, size_t size);
MockActualCall& call_mlock(const void *addr, size_t size) {
    return mock().actualCall("mlock")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size));
}
WRAPPED(mlock);
int __wrap_mlock(const void *addr, size_t size) QUIET(mlock) {
    if (is_mocked("mlock")) {
        return answer<int>(call_mlock(addr, size));
    }
    return __real_mlock(addr, size);
}

// int mlock2(const void *addr, size_t size, unsigned int flags);
MockActualCall& call_mlock2(const void *addr, size_t size, unsigned int flags) {
    return mock().actualCall("mlock2")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(mlock2);
int __wrap_mlock2(const void *addr, size_t size, unsigned int flags) QUIET(mlock2) {
    if (is_mocked("mlock2")) {
        return answer<int>(call_mlock2(addr, size, flags));
    }
    return __real_mlock2(addr, size, flags);
}

// int mlockall(int flags);
MockActualCall& call_mlockall(int flags) {
    return mock().actualCall("mlockall")
        .withParameter("flags", plain(flags));
}
WRAPPED(mlockall);
int __wrap_mlockall(int flags) QUIET(mlockall) {
    if (is_mocked("mlockall")) {
        return answer<int>(call_mlockall(flags));
    }
    return __real_mlockall(flags);
}

// void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);
MockActualCall& call_mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset) {
    return mock().actualCall("mmap")
        .withParameter("addr", address(addr))
        .withParameter("length", plain(length))
        .withParameter("prot", plain(prot))
        .withParameter("flags", plain(flags))
        .withParameter("fd", plain(fd))
        .withParameter("offset", plain(offset));
}
WRAPPED(mmap);
void *__wrap_mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset) QUIET(mmap) {
    if (is_mocked("mmap")) {
        return answer<void *>(call_mmap(addr, length, prot, flags, fd, offset));
    }
    return __real_mmap(addr, length, prot, flags, fd, offset);
}

// int mount(const char *source, const char *target, const char *filesystemtype, unsigned long mountflags, const void *data);
MockActualCall& call_mount(const char *source, const char *target, const char *filesystemtype, unsigned long mountflags, const void *data) {
    return mock().actualCall("mount")
        .withParameter("source", source)
        .withParameter("target", target)
        .withParameter("filesystemtype", filesystemtype)
        .withParameter("mountflags", plain(mountflags))
        .withParameter("data", address(data));
}
WRAPPED(mount);
int __wrap_mount(const char *source, const char *target, const char *filesystemtype, unsigned long mountflags, const void *data) QUIET(mount) {
    if (is_mocked("mount")) {
        return answer<int>(call_mount(source, target, filesystemtype, mountflags, data));
    }
    return __real_mount(source, target, filesystemtype, mountflags, data);
}

#if __GLIBC_PREREQ(2, 36)
// int mount_setattr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr /* in: size bytes */, size_t size);
MockActualCall& call_mount_setattr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr, size_t size) {
    return mock().actualCall("mount_setattr")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
WRAPPED(mount_setattr);
int __wrap_mount_setattr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr, size_t size) QUIET(mount_setattr) {
    if (is_mocked("mount_setattr")) {
        return answer<int>(call_mount_setattr(dirfd, path, flags, attr, size));
    }
    return __real_mount_setattr(dirfd, path, flags, attr, size);
}
#endif

#if __GLIBC_PREREQ(2, 36)
// int move_mount(int from_dirfd, const char *from_path, int to_dirfd, const char *to_path, unsigned int flags);
MockActualCall& call_move_mount(int from_dirfd, const char *from_path, int to_dirfd, const char *to_path, unsigned int flags) {
    return mock().actualCall("move_mount")
        .withParameter("from_dirfd", plain(from_dirfd))
        .withParameter("from_path", from_path)
        .withParameter("to_dirfd", plain(to_dirfd))
        .withParameter("to_path", to_path)
        .withParameter("flags", plain(flags));
}
WRAPPED(move_mount);
int __wrap_move_mount(int from_dirfd, const char *from_path, int to_dirfd, const char *to_path, unsigned int flags) QUIET(move_mount) {
    if (is_mocked("move_mount")) {
        return answer<int>(call_move_mount(from_dirfd, from_path, to_dirfd, to_path, flags));
    }
    return __real_move_mount(from_dirfd, from_path, to_dirfd, to_path, flags);
}
#endif

// int mprotect(void *addr, size_t size, int prot);
MockActualCall& call_mprotect(void *addr, size_t size, int prot) {
    return mock().actualCall("mprotect")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size))
        .withParameter("prot", plain(prot));
}
WRAPPED(mprotect);
int __wrap_mprotect(void *addr, size_t size, int prot) QUIET(mprotect) {
    if (is_mocked("mprotect")) {
        return answer<int>(call_mprotect(addr, size, prot));
    }
    return __real_mprotect(addr, size, prot);
}

// int mq_close(mqd_t mqdes);
MockActualCall& call_mq_close(mqd_t mqdes) {
    return mock().actualCall("mq_close")
        .withParameter("mqdes", plain(mqdes));
}
WRAPPED(mq_close);
int __wrap_mq_close(mqd_t mqdes) QUIET(mq_close) {
    if (is_mocked("mq_close")) {
        return answer<int>(call_mq_close(mqdes));
    }
    return __real_mq_close(mqdes);
}

// int mq_getattr(mqd_t mqdes, struct mq_attr *attr);
MockActualCall& call_mq_getattr(mqd_t mqdes, struct mq_attr *attr) {
    return mock().actualCall("mq_getattr")
        .withParameter("mqdes", plain(mqdes))
        .withOutputParameter("attr", output(attr));
}
WRAPPED(mq_getattr);
int __wrap_mq_getattr(mqd_t mqdes, struct mq_attr *attr) QUIET(mq_getattr) {
    if (is_mocked("mq_getattr")) {
        return answer<int>(call_mq_getattr(mqdes, attr));
    }
    return __real_mq_getattr(mqdes, attr);
}

// int mq_notify(mqd_t mqdes, const struct sigevent *sevp);
MockActualCall& call_mq_notify(mqd_t mqdes, const struct sigevent *sevp) {
    return mock().actualCall("mq_notify")
        .withParameter("mqdes", plain(mqdes))
        .withParameter("sevp", bytes(sevp), sevp == nullptr ? 0 : size_of(sevp));
}
WRAPPED(mq_notify);
int __wrap_mq_notify(mqd_t mqdes, const struct sigevent *sevp) QUIET(mq_notify) {
    if (is_mocked("mq_notify")) {
        return answer<int>(call_mq_notify(mqdes, sevp));
    }
    return __real_mq_notify(mqdes, sevp);
}

// int mq_setattr(mqd_t mqdes, const struct mq_attr *newattr, struct mq_attr *oldattr);
MockActualCall& call_mq_setattr(mqd_t mqdes, const struct mq_attr *newattr, struct mq_attr *oldattr) {
    return mock().actualCall("mq_setattr")
        .withParameter("mqdes", plain(mqdes))
        .withParameter("newattr", bytes(newattr), newattr == nullptr ? 0 : size_of(newattr))
        .withOutputParameter("oldattr", output(oldattr));
}
WRAPPED(mq_setattr);
int __wrap_mq_setattr(mqd_t mqdes, const struct mq_attr *newattr, struct mq_attr *oldattr) QUIET(mq_setattr) {
    if (is_mocked("mq_setattr")) {
        return answer<int>(call_mq_setattr(mqdes, newattr, oldattr));
    }
    return __real_mq_setattr(mqdes, newattr, oldattr);
}

// ssize_t mq_timedreceive(mqd_t mqdes, char msg_ptr[msg_len], size_t msg_len, unsigned int *msg_prio, const struct timespec *abs_timeout);
MockActualCall& call_mq_timedreceive(mqd_t mqdes, char *msg_ptr, size_t msg_len, unsigned int *msg_prio, const struct timespec *abs_timeout) {
    return mock().actualCall("mq_timedreceive")
        .withParameter("mqdes", plain(mqdes))
        .withOutputParameter("msg_ptr", output(msg_ptr))
        .withParameter("msg_len", plain(msg_len))
        .withOutputParameter("msg_prio", output(msg_prio))
        .withParameter("abs_timeout", bytes(abs_timeout), abs_timeout == nullptr ? 0 : size_of(abs_timeout));
}
WRAPPED(mq_timedreceive);
ssize_t __wrap_mq_timedreceive(mqd_t mqdes, char *msg_ptr, size_t msg_len, unsigned int *msg_prio, const struct timespec *abs_timeout) QUIET(mq_timedreceive) {
    if (is_mocked("mq_timedreceive")) {
        return answer<ssize_t>(call_mq_timedreceive(mqdes, msg_ptr, msg_len, msg_prio, abs_timeout));
    }
    return __real_mq_timedreceive(mqdes, msg_ptr, msg_len, msg_prio, abs_timeout);
}

// int mq_timedsend(mqd_t mqdes, const char msg_ptr[msg_len], size_t msg_len, unsigned int msg_prio, const struct timespec *abs_timeout);
MockActualCall& call_mq_timedsend(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned int msg_prio, const struct timespec *abs_timeout) {
    return mock().actualCall("mq_timedsend")
        .withParameter("mqdes", plain(mqdes))
        .withParameter("msg_ptr", bytes(msg_ptr), msg_ptr == nullptr ? 0 : msg_len)
        .withParameter("msg_len", plain(msg_len))
        .withParameter("msg_prio", plain(msg_prio))
        .withParameter("abs_timeout", bytes(abs_timeout), abs_timeout == nullptr ? 0 : size_of(abs_timeout));
}
WRAPPED(mq_timedsend);
int __wrap_mq_timedsend(mqd_t mqdes, const char *msg_ptr, size_t msg_len, unsigned int msg_prio, const struct timespec *abs_timeout) QUIET(mq_timedsend) {
    if (is_mocked("mq_timedsend")) {
        return answer<int>(call_mq_timedsend(mqdes, msg_ptr, msg_len, msg_prio, abs_timeout));
    }
    return __real_mq_timedsend(mqdes, msg_ptr, msg_len, msg_prio, abs_timeout);
}

// int mq_unlink(const char *name);
MockActualCall& call_mq_unlink(const char *name) {
    return mock().actualCall("mq_unlink")
        .withParameter("name", name);
}
WRAPPED(mq_unlink);
int __wrap_mq_unlink(const char *name) QUIET(mq_unlink) {
    if (is_mocked("mq_unlink")) {
        return answer<int>(call_mq_unlink(name));
    }
    return __real_mq_unlink(name);
}

// int msgctl(int msqid, int op, struct msqid_ds *buf /* in, out */);
MockActualCall& call_msgctl(int msqid, int op, struct msqid_ds *buf) {
    return mock().actualCall("msgctl")
        .withParameter("msqid", plain(msqid))
        .withParameter("op", plain(op))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size_of(buf))
        .withOutputParameter("buf", output(buf));
}
WRAPPED(msgctl);
int __wrap_msgctl(int msqid, int op, struct msqid_ds *buf) QUIET(msgctl) {
    if (is_mocked("msgctl")) {
        return answer<int>(call_msgctl(msqid, op, buf));
    }
    return __real_msgctl(msqid, op, buf);
}

// int msgget(key_t key, int msgflg);
MockActualCall& call_msgget(key_t key, int msgflg) {
    return mock().actualCall("msgget")
        .withParameter("key", plain(key))
        .withParameter("msgflg", plain(msgflg));
}
WRAPPED(msgget);
int __wrap_msgget(key_t key, int msgflg) QUIET(msgget) {
    if (is_mocked("msgget")) {
        return answer<int>(call_msgget(key, msgflg));
    }
    return __real_msgget(key, msgflg);
}

// ssize_t msgrcv(int msqid, void msgp[msgsz], size_t msgsz, long msgtyp, int msgflg);
MockActualCall& call_msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg) {
    return mock().actualCall("msgrcv")
        .withParameter("msqid", plain(msqid))
        .withOutputParameter("msgp", output(msgp))
        .withParameter("msgsz", plain(msgsz))
        .withParameter("msgtyp", plain(msgtyp))
        .withParameter("msgflg", plain(msgflg));
}
WRAPPED(msgrcv);
ssize_t __wrap_msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg) QUIET(msgrcv) {
    if (is_mocked("msgrcv")) {
        return answer<ssize_t>(call_msgrcv(msqid, msgp, msgsz, msgtyp, msgflg));
    }
    return __real_msgrcv(msqid, msgp, msgsz, msgtyp, msgflg);
}

// int msgsnd(int msqid, const void msgp[msgsz], size_t msgsz, int msgflg);
MockActualCall& call_msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg) {
    return mock().actualCall("msgsnd")
        .withParameter("msqid", plain(msqid))
        .withParameter("msgp", bytes(msgp), msgp == nullptr ? 0 : msgsz)
        .withParameter("msgsz", plain(msgsz))
        .withParameter("msgflg", plain(msgflg));
}
WRAPPED(msgsnd);
int __wrap_msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg) QUIET(msgsnd) {
    if (is_mocked("msgsnd")) {
        return answer<int>(call_msgsnd(msqid, msgp, msgsz, msgflg));
    }
    return __real_msgsnd(msqid, msgp, msgsz, msgflg);
}

// int msync(void *addr, size_t length, int flags);
MockActualCall& call_msync(void *addr, size_t length, int flags) {
    return mock().actualCall("msync")
        .withParameter("addr", address(addr))
        .withParameter("length", plain(length))
        .withParameter("flags", plain(flags));
}
WRAPPED(msync);
int __wrap_msync(void *addr, size_t length, int flags) QUIET(msync) {
    if (is_mocked("msync")) {
        return answer<int>(call_msync(addr, length, flags));
    }
    return __real_msync(addr, length, flags);
}

// int munlock(const void *addr, size_t size);
MockActualCall& call_munlock(const void *addr, size_t size) {
    return mock().actualCall("munlock")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size));
}
WRAPPED(munlock);
int __wrap_munlock(const void *addr, size_t size) QUIET(munlock) {
    if (is_mocked("munlock")) {
        return answer<int>(call_munlock(addr, size));
    }
    return __real_munlock(addr, size);
}

// int munlockall(void);
MockActualCall& call_munlockall() {
    return mock().actualCall("munlockall");
}
WRAPPED(munlockall);
int __wrap_munlockall() QUIET(munlockall) {
    if (is_mocked("munlockall")) {
        return answer<int>(call_munlockall());
    }
    return __real_munlockall();
}

// int munmap(void *addr, size_t length);
MockActualCall& call_munmap(void *addr, size_t length) {
    return mock().actualCall("munmap")
        .withParameter("addr", address(addr))
        .withParameter("length", plain(length));
}
WRAPPED(munmap);
int __wrap_munmap(void *addr, size_t length) QUIET(munmap) {
    if (is_mocked("munmap")) {
        return answer<int>(call_munmap(addr, length));
    }
    return __real_munmap(addr, length);
}

// int name_to_handle_at(int dirfd, const char *path, struct file_handle *handle /* in, out */, int *mount_id, int flags);
MockActualCall& call_name_to_handle_at(int dirfd, const char *path, struct file_handle *handle, int *mount_id, int flags) {
    return mock().actualCall("name_to_handle_at")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("handle", bytes(handle), handle == nullptr ? 0 : size_of(handle))
        .withOutputParameter("handle", output(handle))
        .withOutputParameter("mount_id", output(mount_id))
        .withParameter("flags", plain(flags));
}
WRAPPED(name_to_handle_at);
int __wrap_name_to_handle_at(int dirfd, const char *path, struct file_handle *handle, int *mount_id, int flags) QUIET(name_to_handle_at) {
    if (is_mocked("name_to_handle_at")) {
        return answer<int>(call_name_to_handle_at(dirfd, path, handle, mount_id, flags));
    }
    return __real_name_to_handle_at(dirfd, path, handle, mount_id, flags);
}

// int nanosleep(const struct timespec *duration, struct timespec *rem);
MockActualCall& call_nanosleep(const struct timespec *duration, struct timespec *rem) {
    return mock().actualCall("nanosleep")
        .withParameter("duration", bytes(duration), duration == nullptr ? 0 : size_of(duration))
        .withOutputParameter("rem", output(rem));
}
WRAPPED(nanosleep);
int __wrap_nanosleep(const struct timespec *duration, struct timespec *rem) QUIET(nanosleep) {
    if (is_mocked("nanosleep")) {
        return answer<int>(call_nanosleep(duration, rem));
    }
    return __real_nanosleep(duration, rem);
}

// int nice(int inc);
MockActualCall& call_nice(int inc) {
    return mock().actualCall("nice")
        .withParameter("inc", plain(inc));
}
WRAPPED(nice);
int __wrap_nice(int inc) QUIET(nice) {
    if (is_mocked("nice")) {
        return niceness(call_nice(inc));
    }
    return __real_nice(inc);
}

// int ntp_adjtime(struct timex *buf /* in, out */);
MockActualCall& call_ntp_adjtime(struct timex *buf) {
    return mock().actualCall("ntp_adjtime")
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size_of(buf))
        .withOutputParameter("buf", output(buf));
}
WRAPPED(ntp_adjtime);
int __wrap_ntp_adjtime(struct timex *buf) QUIET(ntp_adjtime) {
    if (is_mocked("ntp_adjtime")) {
        return answer<int>(call_ntp_adjtime(buf));
    }
    return __real_ntp_adjtime(buf);
}

// int open_by_handle_at(int mount_fd, struct file_handle *handle /* in */, int flags);
MockActualCall& call_open_by_handle_at(int mount_fd, struct file_handle *handle, int flags) {
    return mock().actualCall("open_by_handle_at")
        .withParameter("mount_fd", plain(mount_fd))
        .withParameter("handle", bytes(handle), handle == nullptr ? 0 : size_of(handle))
        .withParameter("flags", plain(flags));
}
WRAPPED(open_by_handle_at);
int __wrap_open_by_handle_at(int mount_fd, struct file_handle *handle, int flags) QUIET(open_by_handle_at) {
    if (is_mocked("open_by_handle_at")) {
        return answer<int>(call_open_by_handle_at(mount_fd, handle, flags));
    }
    return __real_open_by_handle_at(mount_fd, handle, flags);
}

#if __GLIBC_PREREQ(2, 36)
// int open_tree(int dirfd, const char *path, unsigned int flags);
MockActualCall& call_open_tree(int dirfd, const char *path, unsigned int flags) {
    return mock().actualCall("open_tree")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags));
}
WRAPPED(open_tree);
int __wrap_open_tree(int dirfd, const char *path, unsigned int flags) QUIET(open_tree) {
    if (is_mocked("open_tree")) {
        return answer<int>(call_open_tree(dirfd, path, flags));
    }
    return __real_open_tree(dirfd, path, flags);
}
#endif

#if __GLIBC_PREREQ(2, 43)
// int openat2(int dirfd, const char *path, const struct open_how *how /* in: size bytes */, size_t size);
MockActualCall& call_openat2(int dirfd, const char *path, const struct open_how *how, size_t size) {
    return mock().actualCall("openat2")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("how", bytes(how), how == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
WRAPPED(openat2);
int __wrap_openat2(int dirfd, const char *path, const struct open_how *how, size_t size) QUIET(openat2) {
    if (is_mocked("openat2")) {
        return answer<int>(call_openat2(dirfd, path, how, size));
    }
    return __real_openat2(dirfd, path, how, size);
}
#endif

// int pause(void);
MockActualCall& call_pause() {
    return mock().actualCall("pause");
}
WRAPPED(pause);
int __wrap_pause() QUIET(pause) {
    if (is_mocked("pause")) {
        return answer<int>(call_pause());
    }
    return __real_pause();
}

// int personality(unsigned long persona);
MockActualCall& call_personality(unsigned long persona) {
    return mock().actualCall("personality")
        .withParameter("persona", plain(persona));
}
WRAPPED(personality);
int __wrap_personality(unsigned long persona) QUIET(personality) {
    if (is_mocked("personality")) {
        return answer<int>(call_personality(persona));
    }
    return __real_personality(persona);
}

#if __GLIBC_PREREQ(2, 36)
// int pidfd_getfd(int pidfd, int targetfd, unsigned int flags);
MockActualCall& call_pidfd_getfd(int pidfd, int targetfd, unsigned int flags) {
    return mock().actualCall("pidfd_getfd")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("targetfd", plain(targetfd))
        .withParameter("flags", plain(flags));
}
WRAPPED(pidfd_getfd);
int __wrap_pidfd_getfd(int pidfd, int targetfd, unsigned int flags) QUIET(pidfd_getfd) {
    if (is_mocked("pidfd_getfd")) {
        return answer<int>(call_pidfd_getfd(pidfd, targetfd, flags));
    }
    return __real_pidfd_getfd(pidfd, targetfd, flags);
}
#endif

#if __GLIBC_PREREQ(2, 36)
// int pidfd_open(pid_t pid, unsigned int flags);
MockActualCall& call_pidfd_open(pid_t pid, unsigned int flags) {
    return mock().actualCall("pidfd_open")
        .withParameter("pid", plain(pid))
        .withParameter("flags", plain(flags));
}
WRAPPED(pidfd_open);
int __wrap_pidfd_open(pid_t pid, unsigned int flags) QUIET(pidfd_open) {
    if (is_mocked("pidfd_open")) {
        return answer<int>(call_pidfd_open(pid, flags));
    }
    return __real_pidfd_open(pid, flags);
}
#endif

#if __GLIBC_PREREQ(2, 36)
// int pidfd_send_signal(int pidfd, int sig, siginfo_t *info /* in */, unsigned int flags);
MockActualCall& call_pidfd_send_signal(int pidfd, int sig, siginfo_t *info, unsigned int flags) {
    return mock().actualCall("pidfd_send_signal")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("sig", plain(sig))
        .withParameter("info", bytes(info), info == nullptr ? 0 : size_of(info))
        .withParameter("flags", plain(flags));
}
WRAPPED(pidfd_send_signal);
int __wrap_pidfd_send_signal(int pidfd, int sig, siginfo_t *info, unsigned int flags) QUIET(pidfd_send_signal) {
    if (is_mocked("pidfd_send_signal")) {
        return answer<int>(call_pidfd_send_signal(pidfd, sig, info, flags));
    }
    return __real_pidfd_send_signal(pidfd, sig, info, flags);
}
#endif

// int pipe(int pipefd[2]);
MockActualCall& call_pipe(int *pipefd) {
    return mock().actualCall("pipe")
        .withOutputParameter("pipefd", output(pipefd));
}
WRAPPED(pipe);
int __wrap_pipe(int *pipefd) QUIET(pipe) {
    if (is_mocked("pipe")) {
        return answer<int>(call_pipe(pipefd));
    }
    return __real_pipe(pipefd);
}

// int pipe2(int pipefd[2], int flags);
MockActualCall& call_pipe2(int *pipefd, int flags) {
    return mock().actualCall("pipe2")
        .withOutputParameter("pipefd", output(pipefd))
        .withParameter("flags", plain(flags));
}
WRAPPED(pipe2);
int __wrap_pipe2(int *pipefd, int flags) QUIET(pipe2) {
    if (is_mocked("pipe2")) {
        return answer<int>(call_pipe2(pipefd, flags));
    }
    return __real_pipe2(pipefd, flags);
}

// int pkey_alloc(unsigned int flags, unsigned int access_rights);
MockActualCall& call_pkey_alloc(unsigned int flags, unsigned int access_rights) {
    return mock().actualCall("pkey_alloc")
        .withParameter("flags", plain(flags))
        .withParameter("access_rights", plain(access_rights));
}
WRAPPED(pkey_alloc);
int __wrap_pkey_alloc(unsigned int flags, unsigned int access_rights) QUIET(pkey_alloc) {
    if (is_mocked("pkey_alloc")) {
        return answer<int>(call_pkey_alloc(flags, access_rights));
    }
    return __real_pkey_alloc(flags, access_rights);
}

// int pkey_free(int pkey);
MockActualCall& call_pkey_free(int pkey) {
    return mock().actualCall("pkey_free")
        .withParameter("pkey", plain(pkey));
}
WRAPPED(pkey_free);
int __wrap_pkey_free(int pkey) QUIET(pkey_free) {
    if (is_mocked("pkey_free")) {
        return answer<int>(call_pkey_free(pkey));
    }
    return __real_pkey_free(pkey);
}

// int pkey_mprotect(void *addr, size_t size, int prot, int pkey);
MockActualCall& call_pkey_mprotect(void *addr, size_t size, int prot, int pkey) {
    return mock().actualCall("pkey_mprotect")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size))
        .withParameter("prot", plain(prot))
        .withParameter("pkey", plain(pkey));
}
WRAPPED(pkey_mprotect);
int __wrap_pkey_mprotect(void *addr, size_t size, int prot, int pkey) QUIET(pkey_mprotect) {
    if (is_mocked("pkey_mprotect")) {
        return answer<int>(call_pkey_mprotect(addr, size, prot, pkey));
    }
    return __real_pkey_mprotect(addr, size, prot, pkey);
}

// int poll(struct pollfd fds[nfds] /* in, out */, nfds_t nfds, int timeout);
MockActualCall& call_poll(struct pollfd *fds, nfds_t nfds, int timeout) {
    return mock().actualCall("poll")
        .withParameter("fds", bytes(fds), fds == nullptr ? 0 : nfds * sizeof(*fds))
        .withOutputParameter("fds", output(fds))
        .withParameter("nfds", plain(nfds))
        .withParameter("timeout", plain(timeout));
}
WRAPPED(poll);
int __wrap_poll(struct pollfd *fds, nfds_t nfds, int timeout) QUIET(poll) {
    if (is_mocked("poll")) {
        return answer<int>(call_poll(fds, nfds, timeout));
    }
    return __real_poll(fds, nfds, timeout);
}

// int posix_fadvise(int fd, off_t offset, off_t size, int advice);
MockActualCall& call_posix_fadvise(int fd, off_t offset, off_t size, int advice) {
    return mock().actualCall("posix_fadvise")
        .withParameter("fd", plain(fd))
        .withParameter("offset", plain(offset))
        .withParameter("size", plain(size))
        .withParameter("advice", plain(advice));
}
WRAPPED(posix_fadvise);
int __wrap_posix_fadvise(int fd, off_t offset, off_t size, int advice) QUIET(posix_fadvise) {
    if (is_mocked("posix_fadvise")) {
        return error_of(call_posix_fadvise(fd, offset, size, advice));
    }
    return __real_posix_fadvise(fd, offset, size, advice);
}

// int ppoll(struct pollfd fds[nfds] /* in, out */, nfds_t nfds, const struct timespec *tmo_p, const sigset_t *sigmask);
MockActualCall& call_ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec *tmo_p, const sigset_t *sigmask) {
    return mock().actualCall("ppoll")
        .withParameter("fds", bytes(fds), fds == nullptr ? 0 : nfds * sizeof(*fds))
        .withOutputParameter("fds", output(fds))
        .withParameter("nfds", plain(nfds))
        .withParameter("tmo_p", bytes(tmo_p), tmo_p == nullptr ? 0 : size_of(tmo_p))
        .withParameter("sigmask", bytes(sigmask), sigmask == nullptr ? 0 : size_of(sigmask));
}
WRAPPED(ppoll);
int __wrap_ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec *tmo_p, const sigset_t *sigmask) QUIET(ppoll) {
    if (is_mocked("ppoll")) {
        return answer<int>(call_ppoll(fds, nfds, tmo_p, sigmask));
    }
    return __real_ppoll(fds, nfds, tmo_p, sigmask);
}

// ssize_t pread(int fd, void buf[count], size_t count, off_t offset);
MockActualCall& call_pread(int fd, void *buf, size_t count, off_t offset) {
    return mock().actualCall("pread")
        .withParameter("fd", plain(fd))
        .withOutputParameter("buf", output(buf))
        .withParameter("count", plain(count))
        .withParameter("offset", plain(offset));
}
WRAPPED(pread);
ssize_t __wrap_pread(int fd, void *buf, size_t count, off_t offset) QUIET(pread) {
    if (is_mocked("pread")) {
        return answer<ssize_t>(call_pread(fd, buf, count, offset));
    }
    return __real_pread(fd, buf, count, offset);
}

// ssize_t preadv(int fd, const struct iovec iov[iovcnt], int iovcnt, off_t offset);
MockActualCall& call_preadv(int fd, const struct iovec *iov, int iovcnt, off_t offset) {
    return mock().actualCall("preadv")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : iovcnt * sizeof(*iov))
        .withParameter("iovcnt", plain(iovcnt))
        .withParameter("offset", plain(offset));
}
WRAPPED(preadv);
ssize_t __wrap_preadv(int fd, const struct iovec *iov, int iovcnt, off_t offset) QUIET(preadv) {
    if (is_mocked("preadv")) {
        return answer<ssize_t>(call_preadv(fd, iov, iovcnt, offset));
    }
    return __real_preadv(fd, iov, iovcnt, offset);
}

// ssize_t preadv2(int fd, const struct iovec iov[iovcnt], int iovcnt, off_t offset, int flags);
MockActualCall& call_preadv2(int fd, const struct iovec *iov, int iovcnt, off_t offset, int flags) {
    return mock().actualCall("preadv2")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : iovcnt * sizeof(*iov))
        .withParameter("iovcnt", plain(iovcnt))
        .withParameter("offset", plain(offset))
        .withParameter("flags", plain(flags));
}
WRAPPED(preadv2);
ssize_t __wrap_preadv2(int fd, const struct iovec *iov, int iovcnt, off_t offset, int flags) QUIET(preadv2) {
    if (is_mocked("preadv2")) {
        return answer<ssize_t>(call_preadv2(fd, iov, iovcnt, offset, flags));
    }
    return __real_preadv2(fd, iov, iovcnt, offset, flags);
}

// int prlimit(pid_t pid, enum __rlimit_resource resource, const struct rlimit *new_limit, struct rlimit *old_limit);
MockActualCall& call_prlimit(pid_t pid, enum __rlimit_resource resource, const struct rlimit *new_limit, struct rlimit *old_limit) {
    return mock().actualCall("prlimit")
        .withParameter("pid", plain(pid))
        .withParameter("resource", plain(resource))
        .withParameter("new_limit", bytes(new_limit), new_limit == nullptr ? 0 : size_of(new_limit))
        .withOutputParameter("old_limit", output(old_limit));
}
WRAPPED(prlimit);
int __wrap_prlimit(pid_t pid, enum __rlimit_resource resource, const struct rlimit *new_limit, struct rlimit *old_limit) QUIET(prlimit) {
    if (is_mocked("prlimit")) {
        return answer<int>(call_prlimit(pid, resource, new_limit, old_limit));
    }
    return __real_prlimit(pid, resource, new_limit, old_limit);
}

#if __GLIBC_PREREQ(2, 36)
// ssize_t process_madvise(int pidfd, const struct iovec iovec[n], size_t n, int advice, unsigned int flags);
MockActualCall& call_process_madvise(int pidfd, const struct iovec *iovec, size_t n, int advice, unsigned int flags) {
    return mock().actualCall("process_madvise")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("iovec", bytes(iovec), iovec == nullptr ? 0 : n * sizeof(*iovec))
        .withParameter("n", plain(n))
        .withParameter("advice", plain(advice))
        .withParameter("flags", plain(flags));
}
WRAPPED(process_madvise);
ssize_t __wrap_process_madvise(int pidfd, const struct iovec *iovec, size_t n, int advice, unsigned int flags) QUIET(process_madvise) {
    if (is_mocked("process_madvise")) {
        return answer<ssize_t>(call_process_madvise(pidfd, iovec, n, advice, flags));
    }
    return __real_process_madvise(pidfd, iovec, n, advice, flags);
}
#endif

// ssize_t process_vm_readv(pid_t pid, const struct iovec local_iov[liovcnt], unsigned long liovcnt, const struct iovec remote_iov[riovcnt], unsigned long riovcnt, unsigned long flags);
MockActualCall& call_process_vm_readv(pid_t pid, const struct iovec *local_iov, unsigned long liovcnt, const struct iovec *remote_iov, unsigned long riovcnt, unsigned long flags) {
    return mock().actualCall("process_vm_readv")
        .withParameter("pid", plain(pid))
        .withParameter("local_iov", bytes(local_iov), local_iov == nullptr ? 0 : liovcnt * sizeof(*local_iov))
        .withParameter("liovcnt", plain(liovcnt))
        .withParameter("remote_iov", bytes(remote_iov), remote_iov == nullptr ? 0 : riovcnt * sizeof(*remote_iov))
        .withParameter("riovcnt", plain(riovcnt))
        .withParameter("flags", plain(flags));
}
WRAPPED(process_vm_readv);
ssize_t __wrap_process_vm_readv(pid_t pid, const struct iovec *local_iov, unsigned long liovcnt, const struct iovec *remote_iov, unsigned long riovcnt, unsigned long flags) QUIET(process_vm_readv) {
    if (is_mocked("process_vm_readv")) {
        return answer<ssize_t>(call_process_vm_readv(pid, local_iov, liovcnt, remote_iov, riovcnt, flags));
    }
    return __real_process_vm_readv(pid, local_iov, liovcnt, remote_iov, riovcnt, flags);
}

// ssize_t process_vm_writev(pid_t pid, const struct iovec local_iov[liovcnt], unsigned long liovcnt, const struct iovec remote_iov[riovcnt], unsigned long riovcnt, unsigned long flags);
MockActualCall& call_process_vm_writev(pid_t pid, const struct iovec *local_iov, unsigned long liovcnt, const struct iovec *remote_iov, unsigned long riovcnt, unsigned long flags) {
    return mock().actualCall("process_vm_writev")
        .withParameter("pid", plain(pid))
        .withParameter("local_iov", bytes(local_iov), local_iov == nullptr ? 0 : liovcnt * sizeof(*local_iov))
        .withParameter("liovcnt", plain(liovcnt))
        .withParameter("remote_iov", bytes(remote_iov), remote_iov == nullptr ? 0 : riovcnt * sizeof(*remote_iov))
        .withParameter("riovcnt", plain(riovcnt))
        .withParameter("flags", plain(flags));
}
WRAPPED(process_vm_writev);
ssize_t __wrap_process_vm_writev(pid_t pid, const struct iovec *local_iov, unsigned long liovcnt, const struct iovec *remote_iov, unsigned long riovcnt, unsigned long flags) QUIET(process_vm_writev) {
    if (is_mocked("process_vm_writev")) {
        return answer<ssize_t>(call_process_vm_writev(pid, local_iov, liovcnt, remote_iov, riovcnt, flags));
    }
    return __real_process_vm_writev(pid, local_iov, liovcnt, remote_iov, riovcnt, flags);
}

// int pselect(int nfds, fd_set *readfds /* in, out */, fd_set *writefds /* in, out */, fd_set *exceptfds /* in, out */, const struct timespec *timeout, const sigset_t *sigmask);
MockActualCall& call_pselect(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, const struct timespec *timeout, const sigset_t *sigmask) {
    return mock().actualCall("pselect")
        .withParameter("nfds", plain(nfds))
        .withParameter("readfds", bytes(readfds), readfds == nullptr ? 0 : size_of(readfds))
        .withOutputParameter("readfds", output(readfds))
        .withParameter("writefds", bytes(writefds), writefds == nullptr ? 0 : size_of(writefds))
        .withOutputParameter("writefds", output(writefds))
        .withParameter("exceptfds", bytes(exceptfds), exceptfds == nullptr ? 0 : size_of(exceptfds))
        .withOutputParameter("exceptfds", output(exceptfds))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("sigmask", bytes(sigmask), sigmask == nullptr ? 0 : size_of(sigmask));
}
WRAPPED(pselect);
int __wrap_pselect(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, const struct timespec *timeout, const sigset_t *sigmask) QUIET(pselect) {
    if (is_mocked("pselect")) {
        return answer<int>(call_pselect(nfds, readfds, writefds, exceptfds, timeout, sigmask));
    }
    return __real_pselect(nfds, readfds, writefds, exceptfds, timeout, sigmask);
}

// int pthread_kill(pthread_t thread, int sig);
MockActualCall& call_pthread_kill(pthread_t thread, int sig) {
    return mock().actualCall("pthread_kill")
        .withParameter("thread", plain(thread))
        .withParameter("sig", plain(sig));
}
WRAPPED(pthread_kill);
int __wrap_pthread_kill(pthread_t thread, int sig) QUIET(pthread_kill) {
    if (is_mocked("pthread_kill")) {
        return error_of(call_pthread_kill(thread, sig));
    }
    return __real_pthread_kill(thread, sig);
}

// int pthread_sigmask(int how, const sigset_t *set, sigset_t *oldset);
MockActualCall& call_pthread_sigmask(int how, const sigset_t *set, sigset_t *oldset) {
    return mock().actualCall("pthread_sigmask")
        .withParameter("how", plain(how))
        .withParameter("set", bytes(set), set == nullptr ? 0 : size_of(set))
        .withOutputParameter("oldset", output(oldset));
}
WRAPPED(pthread_sigmask);
int __wrap_pthread_sigmask(int how, const sigset_t *set, sigset_t *oldset) QUIET(pthread_sigmask) {
    if (is_mocked("pthread_sigmask")) {
        return error_of(call_pthread_sigmask(how, set, oldset));
    }
    return __real_pthread_sigmask(how, set, oldset);
}

// ssize_t pwrite(int fd, const void buf[count], size_t count, off_t offset);
MockActualCall& call_pwrite(int fd, const void *buf, size_t count, off_t offset) {
    return mock().actualCall("pwrite")
        .withParameter("fd", plain(fd))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : count)
        .withParameter("count", plain(count))
        .withParameter("offset", plain(offset));
}
WRAPPED(pwrite);
ssize_t __wrap_pwrite(int fd, const void *buf, size_t count, off_t offset) QUIET(pwrite) {
    if (is_mocked("pwrite")) {
        return answer<ssize_t>(call_pwrite(fd, buf, count, offset));
    }
    return __real_pwrite(fd, buf, count, offset);
}

// ssize_t pwritev(int fd, const struct iovec iov[iovcnt], int iovcnt, off_t offset);
MockActualCall& call_pwritev(int fd, const struct iovec *iov, int iovcnt, off_t offset) {
    return mock().actualCall("pwritev")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : iovcnt * sizeof(*iov))
        .withParameter("iovcnt", plain(iovcnt))
        .withParameter("offset", plain(offset));
}
WRAPPED(pwritev);
ssize_t __wrap_pwritev(int fd, const struct iovec *iov, int iovcnt, off_t offset) QUIET(pwritev) {
    if (is_mocked("pwritev")) {
        return answer<ssize_t>(call_pwritev(fd, iov, iovcnt, offset));
    }
    return __real_pwritev(fd, iov, iovcnt, offset);
}

// ssize_t pwritev2(int fd, const struct iovec iov[iovcnt], int iovcnt, off_t offset, int flags);
MockActualCall& call_pwritev2(int fd, const struct iovec *iov, int iovcnt, off_t offset, int flags) {
    return mock().actualCall("pwritev2")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : iovcnt * sizeof(*iov))
        .withParameter("iovcnt", plain(iovcnt))
        .withParameter("offset", plain(offset))
        .withParameter("flags", plain(flags));
}
WRAPPED(pwritev2);
ssize_t __wrap_pwritev2(int fd, const struct iovec *iov, int iovcnt, off_t offset, int flags) QUIET(pwritev2) {
    if (is_mocked("pwritev2")) {
        return answer<ssize_t>(call_pwritev2(fd, iov, iovcnt, offset, flags));
    }
    return __real_pwritev2(fd, iov, iovcnt, offset, flags);
}

// int quotactl(int op, const char *special, int id, caddr_t addr /* address */);
MockActualCall& call_quotactl(int op, const char *special, int id, caddr_t addr) {
    return mock().actualCall("quotactl")
        .withParameter("op", plain(op))
        .withParameter("special", special)
        .withParameter("id", plain(id))
        .withParameter("addr", address(addr));
}
WRAPPED(quotactl);
int __wrap_quotactl(int op, const char *special, int id, caddr_t addr) QUIET(quotactl) {
    if (is_mocked("quotactl")) {
        return answer<int>(call_quotactl(op, special, id, addr));
    }
    return __real_quotactl(op, special, id, addr);
}

// ssize_t read(int fd, void buf[count], size_t count);
MockActualCall& call_read(int fd, void *buf, size_t count) {
    return mock().actualCall("read")
        .withParameter("fd", plain(fd))
        .withOutputParameter("buf", output(buf))
        .withParameter("count", plain(count));
}
WRAPPED(read);
ssize_t __wrap_read(int fd, void *buf, size_t count) QUIET(read) {
    if (is_mocked("read")) {
        return answer<ssize_t>(call_read(fd, buf, count));
    }
    return __real_read(fd, buf, count);
}

// ssize_t readahead(int fd, off_t offset, size_t count);
MockActualCall& call_readahead(int fd, off_t offset, size_t count) {
    return mock().actualCall("readahead")
        .withParameter("fd", plain(fd))
        .withParameter("offset", plain(offset))
        .withParameter("count", plain(count));
}
WRAPPED(readahead);
ssize_t __wrap_readahead(int fd, off_t offset, size_t count) QUIET(readahead) {
    if (is_mocked("readahead")) {
        return answer<ssize_t>(call_readahead(fd, offset, count));
    }
    return __real_readahead(fd, offset, count);
}

// ssize_t readlink(const char *path, char buf[bufsiz], size_t bufsiz);
MockActualCall& call_readlink(const char *path, char *buf, size_t bufsiz) {
    return mock().actualCall("readlink")
        .withParameter("path", path)
        .withOutputParameter("buf", output(buf))
        .withParameter("bufsiz", plain(bufsiz));
}
WRAPPED(readlink);
ssize_t __wrap_readlink(const char *path, char *buf, size_t bufsiz) QUIET(readlink) {
    if (is_mocked("readlink")) {
        return answer<ssize_t>(call_readlink(path, buf, bufsiz));
    }
    return __real_readlink(path, buf, bufsiz);
}

// ssize_t readlinkat(int dirfd, const char *path, char buf[bufsiz], size_t bufsiz);
MockActualCall& call_readlinkat(int dirfd, const char *path, char *buf, size_t bufsiz) {
    return mock().actualCall("readlinkat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withOutputParameter("buf", output(buf))
        .withParameter("bufsiz", plain(bufsiz));
}
WRAPPED(readlinkat);
ssize_t __wrap_readlinkat(int dirfd, const char *path, char *buf, size_t bufsiz) QUIET(readlinkat) {
    if (is_mocked("readlinkat")) {
        return answer<ssize_t>(call_readlinkat(dirfd, path, buf, bufsiz));
    }
    return __real_readlinkat(dirfd, path, buf, bufsiz);
}

// ssize_t readv(int fd, const struct iovec iov[iovcnt], int iovcnt);
MockActualCall& call_readv(int fd, const struct iovec *iov, int iovcnt) {
    return mock().actualCall("readv")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : iovcnt * sizeof(*iov))
        .withParameter("iovcnt", plain(iovcnt));
}
WRAPPED(readv);
ssize_t __wrap_readv(int fd, const struct iovec *iov, int iovcnt) QUIET(readv) {
    if (is_mocked("readv")) {
        return answer<ssize_t>(call_readv(fd, iov, iovcnt));
    }
    return __real_readv(fd, iov, iovcnt);
}

// int reboot(int op);
MockActualCall& call_reboot(int op) {
    return mock().actualCall("reboot")
        .withParameter("op", plain(op));
}
WRAPPED(reboot);
int __wrap_reboot(int op) QUIET(reboot) {
    if (is_mocked("reboot")) {
        return answer<int>(call_reboot(op));
    }
    return __real_reboot(op);
}

// ssize_t recv(int sockfd, void buf[size], size_t size, int flags);
MockActualCall& call_recv(int sockfd, void *buf, size_t size, int flags) {
    return mock().actualCall("recv")
        .withParameter("sockfd", plain(sockfd))
        .withOutputParameter("buf", output(buf))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(recv);
ssize_t __wrap_recv(int sockfd, void *buf, size_t size, int flags) QUIET(recv) {
    if (is_mocked("recv")) {
        return answer<ssize_t>(call_recv(sockfd, buf, size, flags));
    }
    return __real_recv(sockfd, buf, size, flags);
}

// ssize_t recvfrom(int sockfd, void buf[size], size_t size, int flags, struct sockaddr *src_addr, socklen_t *addrlen /* in, out */);
MockActualCall& call_recvfrom(int sockfd, void *buf, size_t size, int flags, struct sockaddr *src_addr, socklen_t *addrlen) {
    return mock().actualCall("recvfrom")
        .withParameter("sockfd", plain(sockfd))
        .withOutputParameter("buf", output(buf))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags))
        .withOutputParameter("src_addr", output(src_addr))
        .withParameter("addrlen", bytes(addrlen), addrlen == nullptr ? 0 : size_of(addrlen))
        .withOutputParameter("addrlen", output(addrlen));
}
WRAPPED(recvfrom);
ssize_t __wrap_recvfrom(int sockfd, void *buf, size_t size, int flags, struct sockaddr *src_addr, socklen_t *addrlen) QUIET(recvfrom) {
    if (is_mocked("recvfrom")) {
        return answer<ssize_t>(call_recvfrom(sockfd, buf, size, flags, src_addr, addrlen));
    }
    return __real_recvfrom(sockfd, buf, size, flags, src_addr, addrlen);
}

// int recvmmsg(int sockfd, struct mmsghdr msgvec[n] /* in, out */, unsigned int n, int flags, struct timespec *timeout /* in, out */);
MockActualCall& call_recvmmsg(int sockfd, struct mmsghdr *msgvec, unsigned int n, int flags, struct timespec *timeout) {
    return mock().actualCall("recvmmsg")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("msgvec", bytes(msgvec), msgvec == nullptr ? 0 : n * sizeof(*msgvec))
        .withOutputParameter("msgvec", output(msgvec))
        .withParameter("n", plain(n))
        .withParameter("flags", plain(flags))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withOutputParameter("timeout", output(timeout));
}
WRAPPED(recvmmsg);
int __wrap_recvmmsg(int sockfd, struct mmsghdr *msgvec, unsigned int n, int flags, struct timespec *timeout) QUIET(recvmmsg) {
    if (is_mocked("recvmmsg")) {
        return answer<int>(call_recvmmsg(sockfd, msgvec, n, flags, timeout));
    }
    return __real_recvmmsg(sockfd, msgvec, n, flags, timeout);
}

// ssize_t recvmsg(int sockfd, struct msghdr *msg /* in, out */, int flags);
MockActualCall& call_recvmsg(int sockfd, struct msghdr *msg, int flags) {
    return mock().actualCall("recvmsg")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("msg", bytes(msg), msg == nullptr ? 0 : size_of(msg))
        .withOutputParameter("msg", output(msg))
        .withParameter("flags", plain(flags));
}
WRAPPED(recvmsg);
ssize_t __wrap_recvmsg(int sockfd, struct msghdr *msg, int flags) QUIET(recvmsg) {
    if (is_mocked("recvmsg")) {
        return answer<ssize_t>(call_recvmsg(sockfd, msg, flags));
    }
    return __real_recvmsg(sockfd, msg, flags);
}

// int remap_file_pages(void *addr /* address */, size_t size, int prot, size_t pgoff, int flags);
MockActualCall& call_remap_file_pages(void *addr, size_t size, int prot, size_t pgoff, int flags) {
    return mock().actualCall("remap_file_pages")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size))
        .withParameter("prot", plain(prot))
        .withParameter("pgoff", plain(pgoff))
        .withParameter("flags", plain(flags));
}
WRAPPED(remap_file_pages);
int __wrap_remap_file_pages(void *addr, size_t size, int prot, size_t pgoff, int flags) QUIET(remap_file_pages) {
    if (is_mocked("remap_file_pages")) {
        return answer<int>(call_remap_file_pages(addr, size, prot, pgoff, flags));
    }
    return __real_remap_file_pages(addr, size, prot, pgoff, flags);
}

// int removexattr(const char *path, const char *name);
MockActualCall& call_removexattr(const char *path, const char *name) {
    return mock().actualCall("removexattr")
        .withParameter("path", path)
        .withParameter("name", name);
}
WRAPPED(removexattr);
int __wrap_removexattr(const char *path, const char *name) QUIET(removexattr) {
    if (is_mocked("removexattr")) {
        return answer<int>(call_removexattr(path, name));
    }
    return __real_removexattr(path, name);
}

// int rename(const char *oldpath, const char *newpath);
MockActualCall& call_rename(const char *oldpath, const char *newpath) {
    return mock().actualCall("rename")
        .withParameter("oldpath", oldpath)
        .withParameter("newpath", newpath);
}
WRAPPED(rename);
int __wrap_rename(const char *oldpath, const char *newpath) QUIET(rename) {
    if (is_mocked("rename")) {
        return answer<int>(call_rename(oldpath, newpath));
    }
    return __real_rename(oldpath, newpath);
}

// int renameat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath);
MockActualCall& call_renameat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath) {
    return mock().actualCall("renameat")
        .withParameter("olddirfd", plain(olddirfd))
        .withParameter("oldpath", oldpath)
        .withParameter("newdirfd", plain(newdirfd))
        .withParameter("newpath", newpath);
}
WRAPPED(renameat);
int __wrap_renameat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath) QUIET(renameat) {
    if (is_mocked("renameat")) {
        return answer<int>(call_renameat(olddirfd, oldpath, newdirfd, newpath));
    }
    return __real_renameat(olddirfd, oldpath, newdirfd, newpath);
}

// int renameat2(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, unsigned int flags);
MockActualCall& call_renameat2(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, unsigned int flags) {
    return mock().actualCall("renameat2")
        .withParameter("olddirfd", plain(olddirfd))
        .withParameter("oldpath", oldpath)
        .withParameter("newdirfd", plain(newdirfd))
        .withParameter("newpath", newpath)
        .withParameter("flags", plain(flags));
}
WRAPPED(renameat2);
int __wrap_renameat2(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, unsigned int flags) QUIET(renameat2) {
    if (is_mocked("renameat2")) {
        return answer<int>(call_renameat2(olddirfd, oldpath, newdirfd, newpath, flags));
    }
    return __real_renameat2(olddirfd, oldpath, newdirfd, newpath, flags);
}

// int rmdir(const char *path);
MockActualCall& call_rmdir(const char *path) {
    return mock().actualCall("rmdir")
        .withParameter("path", path);
}
WRAPPED(rmdir);
int __wrap_rmdir(const char *path) QUIET(rmdir) {
    if (is_mocked("rmdir")) {
        return answer<int>(call_rmdir(path));
    }
    return __real_rmdir(path);
}

// void *sbrk(intptr_t increment);
MockActualCall& call_sbrk(intptr_t increment) {
    return mock().actualCall("sbrk")
        .withParameter("increment", plain(increment));
}
WRAPPED(sbrk);
void *__wrap_sbrk(intptr_t increment) QUIET(sbrk) {
    if (is_mocked("sbrk")) {
        return answer<void *>(call_sbrk(increment));
    }
    return __real_sbrk(increment);
}

// int sched_get_priority_max(int policy);
MockActualCall& call_sched_get_priority_max(int policy) {
    return mock().actualCall("sched_get_priority_max")
        .withParameter("policy", plain(policy));
}
WRAPPED(sched_get_priority_max);
int __wrap_sched_get_priority_max(int policy) QUIET(sched_get_priority_max) {
    if (is_mocked("sched_get_priority_max")) {
        return answer<int>(call_sched_get_priority_max(policy));
    }
    return __real_sched_get_priority_max(policy);
}

// int sched_get_priority_min(int policy);
MockActualCall& call_sched_get_priority_min(int policy) {
    return mock().actualCall("sched_get_priority_min")
        .withParameter("policy", plain(policy));
}
WRAPPED(sched_get_priority_min);
int __wrap_sched_get_priority_min(int policy) QUIET(sched_get_priority_min) {
    if (is_mocked("sched_get_priority_min")) {
        return answer<int>(call_sched_get_priority_min(policy));
    }
    return __real_sched_get_priority_min(policy);
}

// int sched_getaffinity(pid_t pid, size_t cpusetsize, cpu_set_t *mask);
MockActualCall& call_sched_getaffinity(pid_t pid, size_t cpusetsize, cpu_set_t *mask) {
    return mock().actualCall("sched_getaffinity")
        .withParameter("pid", plain(pid))
        .withParameter("cpusetsize", plain(cpusetsize))
        .withOutputParameter("mask", output(mask));
}
WRAPPED(sched_getaffinity);
int __wrap_sched_getaffinity(pid_t pid, size_t cpusetsize, cpu_set_t *mask) QUIET(sched_getaffinity) {
    if (is_mocked("sched_getaffinity")) {
        return answer<int>(call_sched_getaffinity(pid, cpusetsize, mask));
    }
    return __real_sched_getaffinity(pid, cpusetsize, mask);
}

#if __GLIBC_PREREQ(2, 41)
// int sched_getattr(pid_t pid, struct sched_attr *attr, unsigned int size, unsigned int flags);
MockActualCall& call_sched_getattr(pid_t pid, struct sched_attr *attr, unsigned int size, unsigned int flags) {
    return mock().actualCall("sched_getattr")
        .withParameter("pid", plain(pid))
        .withOutputParameter("attr", output(attr))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(sched_getattr);
int __wrap_sched_getattr(pid_t pid, struct sched_attr *attr, unsigned int size, unsigned int flags) QUIET(sched_getattr) {
    if (is_mocked("sched_getattr")) {
        return answer<int>(call_sched_getattr(pid, attr, size, flags));
    }
    return __real_sched_getattr(pid, attr, size, flags);
}
#endif

// int sched_getparam(pid_t pid, struct sched_param *param);
MockActualCall& call_sched_getparam(pid_t pid, struct sched_param *param) {
    return mock().actualCall("sched_getparam")
        .withParameter("pid", plain(pid))
        .withOutputParameter("param", output(param));
}
WRAPPED(sched_getparam);
int __wrap_sched_getparam(pid_t pid, struct sched_param *param) QUIET(sched_getparam) {
    if (is_mocked("sched_getparam")) {
        return answer<int>(call_sched_getparam(pid, param));
    }
    return __real_sched_getparam(pid, param);
}

// int sched_getscheduler(pid_t pid);
MockActualCall& call_sched_getscheduler(pid_t pid) {
    return mock().actualCall("sched_getscheduler")
        .withParameter("pid", plain(pid));
}
WRAPPED(sched_getscheduler);
int __wrap_sched_getscheduler(pid_t pid) QUIET(sched_getscheduler) {
    if (is_mocked("sched_getscheduler")) {
        return answer<int>(call_sched_getscheduler(pid));
    }
    return __real_sched_getscheduler(pid);
}

// int sched_rr_get_interval(pid_t pid, struct timespec *tp);
MockActualCall& call_sched_rr_get_interval(pid_t pid, struct timespec *tp) {
    return mock().actualCall("sched_rr_get_interval")
        .withParameter("pid", plain(pid))
        .withOutputParameter("tp", output(tp));
}
WRAPPED(sched_rr_get_interval);
int __wrap_sched_rr_get_interval(pid_t pid, struct timespec *tp) QUIET(sched_rr_get_interval) {
    if (is_mocked("sched_rr_get_interval")) {
        return answer<int>(call_sched_rr_get_interval(pid, tp));
    }
    return __real_sched_rr_get_interval(pid, tp);
}

// int sched_setaffinity(pid_t pid, size_t cpusetsize, const cpu_set_t *mask /* in: cpusetsize bytes */);
MockActualCall& call_sched_setaffinity(pid_t pid, size_t cpusetsize, const cpu_set_t *mask) {
    return mock().actualCall("sched_setaffinity")
        .withParameter("pid", plain(pid))
        .withParameter("cpusetsize", plain(cpusetsize))
        .withParameter("mask", bytes(mask), mask == nullptr ? 0 : cpusetsize);
}
WRAPPED(sched_setaffinity);
int __wrap_sched_setaffinity(pid_t pid, size_t cpusetsize, const cpu_set_t *mask) QUIET(sched_setaffinity) {
    if (is_mocked("sched_setaffinity")) {
        return answer<int>(call_sched_setaffinity(pid, cpusetsize, mask));
    }
    return __real_sched_setaffinity(pid, cpusetsize, mask);
}

#if __GLIBC_PREREQ(2, 41)
// int sched_setattr(pid_t pid, struct sched_attr *attr /* in: size_in(attr) bytes */, unsigned int flags);
MockActualCall& call_sched_setattr(pid_t pid, struct sched_attr *attr, unsigned int flags) {
    return mock().actualCall("sched_setattr")
        .withParameter("pid", plain(pid))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size_in(attr))
        .withParameter("flags", plain(flags));
}
WRAPPED(sched_setattr);
int __wrap_sched_setattr(pid_t pid, struct sched_attr *attr, unsigned int flags) QUIET(sched_setattr) {
    if (is_mocked("sched_setattr")) {
        return answer<int>(call_sched_setattr(pid, attr, flags));
    }
    return __real_sched_setattr(pid, attr, flags);
}
#endif

// int sched_setparam(pid_t pid, const struct sched_param *param);
MockActualCall& call_sched_setparam(pid_t pid, const struct sched_param *param) {
    return mock().actualCall("sched_setparam")
        .withParameter("pid", plain(pid))
        .withParameter("param", bytes(param), param == nullptr ? 0 : size_of(param));
}
WRAPPED(sched_setparam);
int __wrap_sched_setparam(pid_t pid, const struct sched_param *param) QUIET(sched_setparam) {
    if (is_mocked("sched_setparam")) {
        return answer<int>(call_sched_setparam(pid, param));
    }
    return __real_sched_setparam(pid, param);
}

// int sched_setscheduler(pid_t pid, int policy, const struct sched_param *param);
MockActualCall& call_sched_setscheduler(pid_t pid, int policy, const struct sched_param *param) {
    return mock().actualCall("sched_setscheduler")
        .withParameter("pid", plain(pid))
        .withParameter("policy", plain(policy))
        .withParameter("param", bytes(param), param == nullptr ? 0 : size_of(param));
}
WRAPPED(sched_setscheduler);
int __wrap_sched_setscheduler(pid_t pid, int policy, const struct sched_param *param) QUIET(sched_setscheduler) {
    if (is_mocked("sched_setscheduler")) {
        return answer<int>(call_sched_setscheduler(pid, policy, param));
    }
    return __real_sched_setscheduler(pid, policy, param);
}

// int sched_yield(void);
MockActualCall& call_sched_yield() {
    return mock().actualCall("sched_yield");
}
WRAPPED(sched_yield);
int __wrap_sched_yield() QUIET(sched_yield) {
    if (is_mocked("sched_yield")) {
        return answer<int>(call_sched_yield());
    }
    return __real_sched_yield();
}

// int select(int nfds, fd_set *readfds /* in, out */, fd_set *writefds /* in, out */, fd_set *exceptfds /* in, out */, struct timeval *timeout /* in, out */);
MockActualCall& call_select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout) {
    return mock().actualCall("select")
        .withParameter("nfds", plain(nfds))
        .withParameter("readfds", bytes(readfds), readfds == nullptr ? 0 : size_of(readfds))
        .withOutputParameter("readfds", output(readfds))
        .withParameter("writefds", bytes(writefds), writefds == nullptr ? 0 : size_of(writefds))
        .withOutputParameter("writefds", output(writefds))
        .withParameter("exceptfds", bytes(exceptfds), exceptfds == nullptr ? 0 : size_of(exceptfds))
        .withOutputParameter("exceptfds", output(exceptfds))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withOutputParameter("timeout", output(timeout));
}
WRAPPED(select);
int __wrap_select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout) QUIET(select) {
    if (is_mocked("select")) {
        return answer<int>(call_select(nfds, readfds, writefds, exceptfds, timeout));
    }
    return __real_select(nfds, readfds, writefds, exceptfds, timeout);
}

// int semget(key_t key, int nsems, int semflg);
MockActualCall& call_semget(key_t key, int nsems, int semflg) {
    return mock().actualCall("semget")
        .withParameter("key", plain(key))
        .withParameter("nsems", plain(nsems))
        .withParameter("semflg", plain(semflg));
}
WRAPPED(semget);
int __wrap_semget(key_t key, int nsems, int semflg) QUIET(semget) {
    if (is_mocked("semget")) {
        return answer<int>(call_semget(key, nsems, semflg));
    }
    return __real_semget(key, nsems, semflg);
}

// int semop(int semid, struct sembuf sops[nsops] /* in */, size_t nsops);
MockActualCall& call_semop(int semid, struct sembuf *sops, size_t nsops) {
    return mock().actualCall("semop")
        .withParameter("semid", plain(semid))
        .withParameter("sops", bytes(sops), sops == nullptr ? 0 : nsops * sizeof(*sops))
        .withParameter("nsops", plain(nsops));
}
WRAPPED(semop);
int __wrap_semop(int semid, struct sembuf *sops, size_t nsops) QUIET(semop) {
    if (is_mocked("semop")) {
        return answer<int>(call_semop(semid, sops, nsops));
    }
    return __real_semop(semid, sops, nsops);
}

// int semtimedop(int semid, struct sembuf sops[nsops] /* in */, size_t nsops, const struct timespec *timeout);
MockActualCall& call_semtimedop(int semid, struct sembuf *sops, size_t nsops, const struct timespec *timeout) {
    return mock().actualCall("semtimedop")
        .withParameter("semid", plain(semid))
        .withParameter("sops", bytes(sops), sops == nullptr ? 0 : nsops * sizeof(*sops))
        .withParameter("nsops", plain(nsops))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout));
}
WRAPPED(semtimedop);
int __wrap_semtimedop(int semid, struct sembuf *sops, size_t nsops, const struct timespec *timeout) QUIET(semtimedop) {
    if (is_mocked("semtimedop")) {
        return answer<int>(call_semtimedop(semid, sops, nsops, timeout));
    }
    return __real_semtimedop(semid, sops, nsops, timeout);
}

// ssize_t send(int sockfd, const void buf[size], size_t size, int flags);
MockActualCall& call_send(int sockfd, const void *buf, size_t size, int flags) {
    return mock().actualCall("send")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(send);
ssize_t __wrap_send(int sockfd, const void *buf, size_t size, int flags) QUIET(send) {
    if (is_mocked("send")) {
        return answer<ssize_t>(call_send(sockfd, buf, size, flags));
    }
    return __real_send(sockfd, buf, size, flags);
}

// ssize_t sendfile(int out_fd, int in_fd, off_t *offset /* in, out */, size_t count);
MockActualCall& call_sendfile(int out_fd, int in_fd, off_t *offset, size_t count) {
    return mock().actualCall("sendfile")
        .withParameter("out_fd", plain(out_fd))
        .withParameter("in_fd", plain(in_fd))
        .withParameter("offset", bytes(offset), offset == nullptr ? 0 : size_of(offset))
        .withOutputParameter("offset", output(offset))
        .withParameter("count", plain(count));
}
WRAPPED(sendfile);
ssize_t __wrap_sendfile(int out_fd, int in_fd, off_t *offset, size_t count) QUIET(sendfile) {
    if (is_mocked("sendfile")) {
        return answer<ssize_t>(call_sendfile(out_fd, in_fd, offset, count));
    }
    return __real_sendfile(out_fd, in_fd, offset, count);
}

// int sendmmsg(int sockfd, struct mmsghdr msgvec[n] /* in, out */, unsigned int n, int flags);
MockActualCall& call_sendmmsg(int sockfd, struct mmsghdr *msgvec, unsigned int n, int flags) {
    return mock().actualCall("sendmmsg")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("msgvec", bytes(msgvec), msgvec == nullptr ? 0 : n * sizeof(*msgvec))
        .withOutputParameter("msgvec", output(msgvec))
        .withParameter("n", plain(n))
        .withParameter("flags", plain(flags));
}
WRAPPED(sendmmsg);
int __wrap_sendmmsg(int sockfd, struct mmsghdr *msgvec, unsigned int n, int flags) QUIET(sendmmsg) {
    if (is_mocked("sendmmsg")) {
        return answer<int>(call_sendmmsg(sockfd, msgvec, n, flags));
    }
    return __real_sendmmsg(sockfd, msgvec, n, flags);
}

// ssize_t sendmsg(int sockfd, const struct msghdr *msg, int flags);
MockActualCall& call_sendmsg(int sockfd, const struct msghdr *msg, int flags) {
    return mock().actualCall("sendmsg")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("msg", bytes(msg), msg == nullptr ? 0 : size_of(msg))
        .withParameter("flags", plain(flags));
}
WRAPPED(sendmsg);
ssize_t __wrap_sendmsg(int sockfd, const struct msghdr *msg, int flags) QUIET(sendmsg) {
    if (is_mocked("sendmsg")) {
        return answer<ssize_t>(call_sendmsg(sockfd, msg, flags));
    }
    return __real_sendmsg(sockfd, msg, flags);
}

// ssize_t sendto(int sockfd, const void buf[size], size_t size, int flags, const struct sockaddr *dest_addr /* in: addrlen bytes */, socklen_t addrlen);
MockActualCall& call_sendto(int sockfd, const void *buf, size_t size, int flags, const struct sockaddr *dest_addr, socklen_t addrlen) {
    return mock().actualCall("sendto")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags))
        .withParameter("dest_addr", bytes(dest_addr), dest_addr == nullptr ? 0 : addrlen)
        .withParameter("addrlen", plain(addrlen));
}
WRAPPED(sendto);
ssize_t __wrap_sendto(int sockfd, const void *buf, size_t size, int flags, const struct sockaddr *dest_addr, socklen_t addrlen) QUIET(sendto) {
    if (is_mocked("sendto")) {
        return answer<ssize_t>(call_sendto(sockfd, buf, size, flags, dest_addr, addrlen));
    }
    return __real_sendto(sockfd, buf, size, flags, dest_addr, addrlen);
}

// int setdomainname(const char name[size], size_t size);
MockActualCall& call_setdomainname(const char *name, size_t size) {
    return mock().actualCall("setdomainname")
        .withParameter("name", bytes(name), name == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
WRAPPED(setdomainname);
int __wrap_setdomainname(const char *name, size_t size) QUIET(setdomainname) {
    if (is_mocked("setdomainname")) {
        return answer<int>(call_setdomainname(name, size));
    }
    return __real_setdomainname(name, size);
}

// int setegid(gid_t egid);
MockActualCall& call_setegid(gid_t egid) {
    return mock().actualCall("setegid")
        .withParameter("egid", plain(egid));
}
WRAPPED(setegid);
int __wrap_setegid(gid_t egid) QUIET(setegid) {
    if (is_mocked("setegid")) {
        return answer<int>(call_setegid(egid));
    }
    return __real_setegid(egid);
}

// int seteuid(uid_t euid);
MockActualCall& call_seteuid(uid_t euid) {
    return mock().actualCall("seteuid")
        .withParameter("euid", plain(euid));
}
WRAPPED(seteuid);
int __wrap_seteuid(uid_t euid) QUIET(seteuid) {
    if (is_mocked("seteuid")) {
        return answer<int>(call_seteuid(euid));
    }
    return __real_seteuid(euid);
}

// int setfsgid(gid_t fsgid);
MockActualCall& call_setfsgid(gid_t fsgid) {
    return mock().actualCall("setfsgid")
        .withParameter("fsgid", plain(fsgid));
}
WRAPPED(setfsgid);
int __wrap_setfsgid(gid_t fsgid) QUIET(setfsgid) {
    if (is_mocked("setfsgid")) {
        return answer<int>(call_setfsgid(fsgid));
    }
    return __real_setfsgid(fsgid);
}

// int setfsuid(uid_t fsuid);
MockActualCall& call_setfsuid(uid_t fsuid) {
    return mock().actualCall("setfsuid")
        .withParameter("fsuid", plain(fsuid));
}
WRAPPED(setfsuid);
int __wrap_setfsuid(uid_t fsuid) QUIET(setfsuid) {
    if (is_mocked("setfsuid")) {
        return answer<int>(call_setfsuid(fsuid));
    }
    return __real_setfsuid(fsuid);
}

// int setgid(gid_t gid);
MockActualCall& call_setgid(gid_t gid) {
    return mock().actualCall("setgid")
        .withParameter("gid", plain(gid));
}
WRAPPED(setgid);
int __wrap_setgid(gid_t gid) QUIET(setgid) {
    if (is_mocked("setgid")) {
        return answer<int>(call_setgid(gid));
    }
    return __real_setgid(gid);
}

// int setgroups(size_t size, const gid_t list[size]);
MockActualCall& call_setgroups(size_t size, const gid_t *list) {
    return mock().actualCall("setgroups")
        .withParameter("size", plain(size))
        .withParameter("list", bytes(list), list == nullptr ? 0 : size * sizeof(*list));
}
WRAPPED(setgroups);
int __wrap_setgroups(size_t size, const gid_t *list) QUIET(setgroups) {
    if (is_mocked("setgroups")) {
        return answer<int>(call_setgroups(size, list));
    }
    return __real_setgroups(size, list);
}

// int sethostname(const char name[size], size_t size);
MockActualCall& call_sethostname(const char *name, size_t size) {
    return mock().actualCall("sethostname")
        .withParameter("name", bytes(name), name == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
WRAPPED(sethostname);
int __wrap_sethostname(const char *name, size_t size) QUIET(sethostname) {
    if (is_mocked("sethostname")) {
        return answer<int>(call_sethostname(name, size));
    }
    return __real_sethostname(name, size);
}

// int setitimer(__itimer_which_t which, const struct itimerval *new_value, struct itimerval *old_value);
MockActualCall& call_setitimer(__itimer_which_t which, const struct itimerval *new_value, struct itimerval *old_value) {
    return mock().actualCall("setitimer")
        .withParameter("which", plain(which))
        .withParameter("new_value", bytes(new_value), new_value == nullptr ? 0 : size_of(new_value))
        .withOutputParameter("old_value", output(old_value));
}
WRAPPED(setitimer);
int __wrap_setitimer(__itimer_which_t which, const struct itimerval *new_value, struct itimerval *old_value) QUIET(setitimer) {
    if (is_mocked("setitimer")) {
        return answer<int>(call_setitimer(which, new_value, old_value));
    }
    return __real_setitimer(which, new_value, old_value);
}

// int setns(int fd, int nstype);
MockActualCall& call_setns(int fd, int nstype) {
    return mock().actualCall("setns")
        .withParameter("fd", plain(fd))
        .withParameter("nstype", plain(nstype));
}
WRAPPED(setns);
int __wrap_setns(int fd, int nstype) QUIET(setns) {
    if (is_mocked("setns")) {
        return answer<int>(call_setns(fd, nstype));
    }
    return __real_setns(fd, nstype);
}

// int setpgid(pid_t pid, pid_t pgid);
MockActualCall& call_setpgid(pid_t pid, pid_t pgid) {
    return mock().actualCall("setpgid")
        .withParameter("pid", plain(pid))
        .withParameter("pgid", plain(pgid));
}
WRAPPED(setpgid);
int __wrap_setpgid(pid_t pid, pid_t pgid) QUIET(setpgid) {
    if (is_mocked("setpgid")) {
        return answer<int>(call_setpgid(pid, pgid));
    }
    return __real_setpgid(pid, pgid);
}

// int setpgrp(void);
MockActualCall& call_setpgrp() {
    return mock().actualCall("setpgrp");
}
WRAPPED(setpgrp);
int __wrap_setpgrp() QUIET(setpgrp) {
    if (is_mocked("setpgrp")) {
        return answer<int>(call_setpgrp());
    }
    return __real_setpgrp();
}

// int setpriority(__priority_which_t which, id_t who, int prio);
MockActualCall& call_setpriority(__priority_which_t which, id_t who, int prio) {
    return mock().actualCall("setpriority")
        .withParameter("which", plain(which))
        .withParameter("who", plain(who))
        .withParameter("prio", plain(prio));
}
WRAPPED(setpriority);
int __wrap_setpriority(__priority_which_t which, id_t who, int prio) QUIET(setpriority) {
    if (is_mocked("setpriority")) {
        return answer<int>(call_setpriority(which, who, prio));
    }
    return __real_setpriority(which, who, prio);
}

// int setregid(gid_t rgid, gid_t egid);
MockActualCall& call_setregid(gid_t rgid, gid_t egid) {
    return mock().actualCall("setregid")
        .withParameter("rgid", plain(rgid))
        .withParameter("egid", plain(egid));
}
WRAPPED(setregid);
int __wrap_setregid(gid_t rgid, gid_t egid) QUIET(setregid) {
    if (is_mocked("setregid")) {
        return answer<int>(call_setregid(rgid, egid));
    }
    return __real_setregid(rgid, egid);
}

// int setresgid(gid_t rgid, gid_t egid, gid_t sgid);
MockActualCall& call_setresgid(gid_t rgid, gid_t egid, gid_t sgid) {
    return mock().actualCall("setresgid")
        .withParameter("rgid", plain(rgid))
        .withParameter("egid", plain(egid))
        .withParameter("sgid", plain(sgid));
}
WRAPPED(setresgid);
int __wrap_setresgid(gid_t rgid, gid_t egid, gid_t sgid) QUIET(setresgid) {
    if (is_mocked("setresgid")) {
        return answer<int>(call_setresgid(rgid, egid, sgid));
    }
    return __real_setresgid(rgid, egid, sgid);
}

// int setresuid(uid_t ruid, uid_t euid, uid_t suid);
MockActualCall& call_setresuid(uid_t ruid, uid_t euid, uid_t suid) {
    return mock().actualCall("setresuid")
        .withParameter("ruid", plain(ruid))
        .withParameter("euid", plain(euid))
        .withParameter("suid", plain(suid));
}
WRAPPED(setresuid);
int __wrap_setresuid(uid_t ruid, uid_t euid, uid_t suid) QUIET(setresuid) {
    if (is_mocked("setresuid")) {
        return answer<int>(call_setresuid(ruid, euid, suid));
    }
    return __real_setresuid(ruid, euid, suid);
}

// int setreuid(uid_t ruid, uid_t euid);
MockActualCall& call_setreuid(uid_t ruid, uid_t euid) {
    return mock().actualCall("setreuid")
        .withParameter("ruid", plain(ruid))
        .withParameter("euid", plain(euid));
}
WRAPPED(setreuid);
int __wrap_setreuid(uid_t ruid, uid_t euid) QUIET(setreuid) {
    if (is_mocked("setreuid")) {
        return answer<int>(call_setreuid(ruid, euid));
    }
    return __real_setreuid(ruid, euid);
}

// int setrlimit(__rlimit_resource_t resource, const struct rlimit *rlim);
MockActualCall& call_setrlimit(__rlimit_resource_t resource, const struct rlimit *rlim) {
    return mock().actualCall("setrlimit")
        .withParameter("resource", plain(resource))
        .withParameter("rlim", bytes(rlim), rlim == nullptr ? 0 : size_of(rlim));
}
WRAPPED(setrlimit);
int __wrap_setrlimit(__rlimit_resource_t resource, const struct rlimit *rlim) QUIET(setrlimit) {
    if (is_mocked("setrlimit")) {
        return answer<int>(call_setrlimit(resource, rlim));
    }
    return __real_setrlimit(resource, rlim);
}

// pid_t setsid(void);
MockActualCall& call_setsid() {
    return mock().actualCall("setsid");
}
WRAPPED(setsid);
pid_t __wrap_setsid() QUIET(setsid) {
    if (is_mocked("setsid")) {
        return answer<pid_t>(call_setsid());
    }
    return __real_setsid();
}

// int setsockopt(int sockfd, int level, int optname, const void optval[optlen], socklen_t optlen);
MockActualCall& call_setsockopt(int sockfd, int level, int optname, const void *optval, socklen_t optlen) {
    return mock().actualCall("setsockopt")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("level", plain(level))
        .withParameter("optname", plain(optname))
        .withParameter("optval", bytes(optval), optval == nullptr ? 0 : optlen)
        .withParameter("optlen", plain(optlen));
}
WRAPPED(setsockopt);
int __wrap_setsockopt(int sockfd, int level, int optname, const void *optval, socklen_t optlen) QUIET(setsockopt) {
    if (is_mocked("setsockopt")) {
        return answer<int>(call_setsockopt(sockfd, level, optname, optval, optlen));
    }
    return __real_setsockopt(sockfd, level, optname, optval, optlen);
}

// int settimeofday(const struct timeval *tv, const struct timezone *tz);
MockActualCall& call_settimeofday(const struct timeval *tv, const struct timezone *tz) {
    return mock().actualCall("settimeofday")
        .withParameter("tv", bytes(tv), tv == nullptr ? 0 : size_of(tv))
        .withParameter("tz", bytes(tz), tz == nullptr ? 0 : size_of(tz));
}
WRAPPED(settimeofday);
int __wrap_settimeofday(const struct timeval *tv, const struct timezone *tz) QUIET(settimeofday) {
    if (is_mocked("settimeofday")) {
        return answer<int>(call_settimeofday(tv, tz));
    }
    return __real_settimeofday(tv, tz);
}

// int setuid(uid_t uid);
MockActualCall& call_setuid(uid_t uid) {
    return mock().actualCall("setuid")
        .withParameter("uid", plain(uid));
}
WRAPPED(setuid);
int __wrap_setuid(uid_t uid) QUIET(setuid) {
    if (is_mocked("setuid")) {
        return answer<int>(call_setuid(uid));
    }
    return __real_setuid(uid);
}

// int setxattr(const char *path, const char *name, const void value[size], size_t size, int flags);
MockActualCall& call_setxattr(const char *path, const char *name, const void *value, size_t size, int flags) {
    return mock().actualCall("setxattr")
        .withParameter("path", path)
        .withParameter("name", name)
        .withParameter("value", bytes(value), value == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(setxattr);
int __wrap_setxattr(const char *path, const char *name, const void *value, size_t size, int flags) QUIET(setxattr) {
    if (is_mocked("setxattr")) {
        return answer<int>(call_setxattr(path, name, value, size, flags));
    }
    return __real_setxattr(path, name, value, size, flags);
}

// void *shmat(int shmid, const void *shmaddr, int shmflg);
MockActualCall& call_shmat(int shmid, const void *shmaddr, int shmflg) {
    return mock().actualCall("shmat")
        .withParameter("shmid", plain(shmid))
        .withParameter("shmaddr", address(shmaddr))
        .withParameter("shmflg", plain(shmflg));
}
WRAPPED(shmat);
void *__wrap_shmat(int shmid, const void *shmaddr, int shmflg) QUIET(shmat) {
    if (is_mocked("shmat")) {
        return answer<void *>(call_shmat(shmid, shmaddr, shmflg));
    }
    return __real_shmat(shmid, shmaddr, shmflg);
}

// int shmctl(int shmid, int op, struct shmid_ds *buf /* in, out */);
MockActualCall& call_shmctl(int shmid, int op, struct shmid_ds *buf) {
    return mock().actualCall("shmctl")
        .withParameter("shmid", plain(shmid))
        .withParameter("op", plain(op))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : size_of(buf))
        .withOutputParameter("buf", output(buf));
}
WRAPPED(shmctl);
int __wrap_shmctl(int shmid, int op, struct shmid_ds *buf) QUIET(shmctl) {
    if (is_mocked("shmctl")) {
        return answer<int>(call_shmctl(shmid, op, buf));
    }
    return __real_shmctl(shmid, op, buf);
}

// int shmdt(const void *shmaddr);
MockActualCall& call_shmdt(const void *shmaddr) {
    return mock().actualCall("shmdt")
        .withParameter("shmaddr", address(shmaddr));
}
WRAPPED(shmdt);
int __wrap_shmdt(const void *shmaddr) QUIET(shmdt) {
    if (is_mocked("shmdt")) {
        return answer<int>(call_shmdt(shmaddr));
    }
    return __real_shmdt(shmaddr);
}

// int shmget(key_t key, size_t size, int shmflg);
MockActualCall& call_shmget(key_t key, size_t size, int shmflg) {
    return mock().actualCall("shmget")
        .withParameter("key", plain(key))
        .withParameter("size", plain(size))
        .withParameter("shmflg", plain(shmflg));
}
WRAPPED(shmget);
int __wrap_shmget(key_t key, size_t size, int shmflg) QUIET(shmget) {
    if (is_mocked("shmget")) {
        return answer<int>(call_shmget(key, size, shmflg));
    }
    return __real_shmget(key, size, shmflg);
}

// int shutdown(int sockfd, int how);
MockActualCall& call_shutdown(int sockfd, int how) {
    return mock().actualCall("shutdown")
        .withParameter("sockfd", plain(sockfd))
        .withParameter("how", plain(how));
}
WRAPPED(shutdown);
int __wrap_shutdown(int sockfd, int how) QUIET(shutdown) {
    if (is_mocked("shutdown")) {
        return answer<int>(call_shutdown(sockfd, how));
    }
    return __real_shutdown(sockfd, how);
}

// int sigaction(int signum, const struct sigaction *act, struct sigaction *oldact);
MockActualCall& call_sigaction(int signum, const struct sigaction *act, struct sigaction *oldact) {
    return mock().actualCall("sigaction")
        .withParameter("signum", plain(signum))
        .withParameter("act", bytes(act), act == nullptr ? 0 : size_of(act))
        .withOutputParameter("oldact", output(oldact));
}
WRAPPED(sigaction);
int __wrap_sigaction(int signum, const struct sigaction *act, struct sigaction *oldact) QUIET(sigaction) {
    if (is_mocked("sigaction")) {
        return answer<int>(call_sigaction(signum, act, oldact));
    }
    return __real_sigaction(signum, act, oldact);
}

// int sigaltstack(const stack_t *ss, stack_t *old_ss);
MockActualCall& call_sigaltstack(const stack_t *ss, stack_t *old_ss) {
    return mock().actualCall("sigaltstack")
        .withParameter("ss", bytes(ss), ss == nullptr ? 0 : size_of(ss))
        .withOutputParameter("old_ss", output(old_ss));
}
WRAPPED(sigaltstack);
int __wrap_sigaltstack(const stack_t *ss, stack_t *old_ss) QUIET(sigaltstack) {
    if (is_mocked("sigaltstack")) {
        return answer<int>(call_sigaltstack(ss, old_ss));
    }
    return __real_sigaltstack(ss, old_ss);
}

// sighandler_t signal(int signum, sighandler_t handler);
MockActualCall& call_signal(int signum, sighandler_t handler) {
    return mock().actualCall("signal")
        .withParameter("signum", plain(signum))
        .withParameter("handler", function(handler));
}
WRAPPED(signal);
sighandler_t __wrap_signal(int signum, sighandler_t handler) QUIET(signal) {
    if (is_mocked("signal")) {
        return answer<sighandler_t>(call_signal(signum, handler));
    }
    return __real_signal(signum, handler);
}

// int signalfd(int fd, const sigset_t *mask, int flags);
MockActualCall& call_signalfd(int fd, const sigset_t *mask, int flags) {
    return mock().actualCall("signalfd")
        .withParameter("fd", plain(fd))
        .withParameter("mask", bytes(mask), mask == nullptr ? 0 : size_of(mask))
        .withParameter("flags", plain(flags));
}
WRAPPED(signalfd);
int __wrap_signalfd(int fd, const sigset_t *mask, int flags) QUIET(signalfd) {
    if (is_mocked("signalfd")) {
        return answer<int>(call_signalfd(fd, mask, flags));
    }
    return __real_signalfd(fd, mask, flags);
}

// int sigpending(sigset_t *set);
MockActualCall& call_sigpending(sigset_t *set) {
    return mock().actualCall("sigpending")
        .withOutputParameter("set", output(set));
}
WRAPPED(sigpending);
int __wrap_sigpending(sigset_t *set) QUIET(sigpending) {
    if (is_mocked("sigpending")) {
        return answer<int>(call_sigpending(set));
    }
    return __real_sigpending(set);
}

// int sigprocmask(int how, const sigset_t *set, sigset_t *oldset);
MockActualCall& call_sigprocmask(int how, const sigset_t *set, sigset_t *oldset) {
    return mock().actualCall("sigprocmask")
        .withParameter("how", plain(how))
        .withParameter("set", bytes(set), set == nullptr ? 0 : size_of(set))
        .withOutputParameter("oldset", output(oldset));
}
WRAPPED(sigprocmask);
int __wrap_sigprocmask(int how, const sigset_t *set, sigset_t *oldset) QUIET(sigprocmask) {
    if (is_mocked("sigprocmask")) {
        return answer<int>(call_sigprocmask(how, set, oldset));
    }
    return __real_sigprocmask(how, set, oldset);
}

// int sigsuspend(const sigset_t *mask);
MockActualCall& call_sigsuspend(const sigset_t *mask) {
    return mock().actualCall("sigsuspend")
        .withParameter("mask", bytes(mask), mask == nullptr ? 0 : size_of(mask));
}
WRAPPED(sigsuspend);
int __wrap_sigsuspend(const sigset_t *mask) QUIET(sigsuspend) {
    if (is_mocked("sigsuspend")) {
        return answer<int>(call_sigsuspend(mask));
    }
    return __real_sigsuspend(mask);
}

// int sigtimedwait(const sigset_t *set, siginfo_t *info, const struct timespec *timeout);
MockActualCall& call_sigtimedwait(const sigset_t *set, siginfo_t *info, const struct timespec *timeout) {
    return mock().actualCall("sigtimedwait")
        .withParameter("set", bytes(set), set == nullptr ? 0 : size_of(set))
        .withOutputParameter("info", output(info))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout));
}
WRAPPED(sigtimedwait);
int __wrap_sigtimedwait(const sigset_t *set, siginfo_t *info, const struct timespec *timeout) QUIET(sigtimedwait) {
    if (is_mocked("sigtimedwait")) {
        return answer<int>(call_sigtimedwait(set, info, timeout));
    }
    return __real_sigtimedwait(set, info, timeout);
}

// int sigwaitinfo(const sigset_t *set, siginfo_t *info);
MockActualCall& call_sigwaitinfo(const sigset_t *set, siginfo_t *info) {
    return mock().actualCall("sigwaitinfo")
        .withParameter("set", bytes(set), set == nullptr ? 0 : size_of(set))
        .withOutputParameter("info", output(info));
}
WRAPPED(sigwaitinfo);
int __wrap_sigwaitinfo(const sigset_t *set, siginfo_t *info) QUIET(sigwaitinfo) {
    if (is_mocked("sigwaitinfo")) {
        return answer<int>(call_sigwaitinfo(set, info));
    }
    return __real_sigwaitinfo(set, info);
}

// int socket(int domain, int type, int protocol);
MockActualCall& call_socket(int domain, int type, int protocol) {
    return mock().actualCall("socket")
        .withParameter("domain", plain(domain))
        .withParameter("type", plain(type))
        .withParameter("protocol", plain(protocol));
}
WRAPPED(socket);
int __wrap_socket(int domain, int type, int protocol) QUIET(socket) {
    if (is_mocked("socket")) {
        return answer<int>(call_socket(domain, type, protocol));
    }
    return __real_socket(domain, type, protocol);
}

// int socketpair(int domain, int type, int protocol, int sv[2]);
MockActualCall& call_socketpair(int domain, int type, int protocol, int *sv) {
    return mock().actualCall("socketpair")
        .withParameter("domain", plain(domain))
        .withParameter("type", plain(type))
        .withParameter("protocol", plain(protocol))
        .withOutputParameter("sv", output(sv));
}
WRAPPED(socketpair);
int __wrap_socketpair(int domain, int type, int protocol, int *sv) QUIET(socketpair) {
    if (is_mocked("socketpair")) {
        return answer<int>(call_socketpair(domain, type, protocol, sv));
    }
    return __real_socketpair(domain, type, protocol, sv);
}

// ssize_t splice(int fd_in, off_t *off_in /* in, out */, int fd_out, off_t *off_out /* in, out */, size_t size, unsigned int flags);
MockActualCall& call_splice(int fd_in, off_t *off_in, int fd_out, off_t *off_out, size_t size, unsigned int flags) {
    return mock().actualCall("splice")
        .withParameter("fd_in", plain(fd_in))
        .withParameter("off_in", bytes(off_in), off_in == nullptr ? 0 : size_of(off_in))
        .withOutputParameter("off_in", output(off_in))
        .withParameter("fd_out", plain(fd_out))
        .withParameter("off_out", bytes(off_out), off_out == nullptr ? 0 : size_of(off_out))
        .withOutputParameter("off_out", output(off_out))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(splice);
ssize_t __wrap_splice(int fd_in, off_t *off_in, int fd_out, off_t *off_out, size_t size, unsigned int flags) QUIET(splice) {
    if (is_mocked("splice")) {
        return answer<ssize_t>(call_splice(fd_in, off_in, fd_out, off_out, size, flags));
    }
    return __real_splice(fd_in, off_in, fd_out, off_out, size, flags);
}

#if __GLIBC_PREREQ(2, 33)
// int stat(const char *path, struct stat *statbuf);
MockActualCall& call_stat(const char *path, struct stat *statbuf) {
    return mock().actualCall("stat")
        .withParameter("path", path)
        .withOutputParameter("statbuf", output(statbuf));
}
WRAPPED(stat);
int __wrap_stat(const char *path, struct stat *statbuf) QUIET(stat) {
    if (is_mocked("stat")) {
        return answer<int>(call_stat(path, statbuf));
    }
    return __real_stat(path, statbuf);
}
#endif

// int statfs(const char *path, struct statfs *buf);
MockActualCall& call_statfs(const char *path, struct statfs *buf) {
    return mock().actualCall("statfs")
        .withParameter("path", path)
        .withOutputParameter("buf", output(buf));
}
WRAPPED(statfs);
int __wrap_statfs(const char *path, struct statfs *buf) QUIET(statfs) {
    if (is_mocked("statfs")) {
        return answer<int>(call_statfs(path, buf));
    }
    return __real_statfs(path, buf);
}

// int statx(int dirfd, const char *path, int flags, unsigned int mask, struct statx *statxbuf);
MockActualCall& call_statx(int dirfd, const char *path, int flags, unsigned int mask, struct statx *statxbuf) {
    return mock().actualCall("statx")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags))
        .withParameter("mask", plain(mask))
        .withOutputParameter("statxbuf", output(statxbuf));
}
WRAPPED(statx);
int __wrap_statx(int dirfd, const char *path, int flags, unsigned int mask, struct statx *statxbuf) QUIET(statx) {
    if (is_mocked("statx")) {
        return answer<int>(call_statx(dirfd, path, flags, mask, statxbuf));
    }
    return __real_statx(dirfd, path, flags, mask, statxbuf);
}

// int swapoff(const char *path);
MockActualCall& call_swapoff(const char *path) {
    return mock().actualCall("swapoff")
        .withParameter("path", path);
}
WRAPPED(swapoff);
int __wrap_swapoff(const char *path) QUIET(swapoff) {
    if (is_mocked("swapoff")) {
        return answer<int>(call_swapoff(path));
    }
    return __real_swapoff(path);
}

// int swapon(const char *path, int swapflags);
MockActualCall& call_swapon(const char *path, int swapflags) {
    return mock().actualCall("swapon")
        .withParameter("path", path)
        .withParameter("swapflags", plain(swapflags));
}
WRAPPED(swapon);
int __wrap_swapon(const char *path, int swapflags) QUIET(swapon) {
    if (is_mocked("swapon")) {
        return answer<int>(call_swapon(path, swapflags));
    }
    return __real_swapon(path, swapflags);
}

// int symlink(const char *target, const char *linkpath);
MockActualCall& call_symlink(const char *target, const char *linkpath) {
    return mock().actualCall("symlink")
        .withParameter("target", target)
        .withParameter("linkpath", linkpath);
}
WRAPPED(symlink);
int __wrap_symlink(const char *target, const char *linkpath) QUIET(symlink) {
    if (is_mocked("symlink")) {
        return answer<int>(call_symlink(target, linkpath));
    }
    return __real_symlink(target, linkpath);
}

// int symlinkat(const char *target, int newdirfd, const char *linkpath);
MockActualCall& call_symlinkat(const char *target, int newdirfd, const char *linkpath) {
    return mock().actualCall("symlinkat")
        .withParameter("target", target)
        .withParameter("newdirfd", plain(newdirfd))
        .withParameter("linkpath", linkpath);
}
WRAPPED(symlinkat);
int __wrap_symlinkat(const char *target, int newdirfd, const char *linkpath) QUIET(symlinkat) {
    if (is_mocked("symlinkat")) {
        return answer<int>(call_symlinkat(target, newdirfd, linkpath));
    }
    return __real_symlinkat(target, newdirfd, linkpath);
}

// void sync(void);
MockActualCall& call_sync() {
    return mock().actualCall("sync");
}
WRAPPED(sync);
void __wrap_sync() QUIET(sync) {
    if (is_mocked("sync")) {
        answer<void>(call_sync());
    }
    __real_sync();
}

// int sync_file_range(int fd, off_t offset, off_t nbytes, unsigned int flags);
MockActualCall& call_sync_file_range(int fd, off_t offset, off_t nbytes, unsigned int flags) {
    return mock().actualCall("sync_file_range")
        .withParameter("fd", plain(fd))
        .withParameter("offset", plain(offset))
        .withParameter("nbytes", plain(nbytes))
        .withParameter("flags", plain(flags));
}
WRAPPED(sync_file_range);
int __wrap_sync_file_range(int fd, off_t offset, off_t nbytes, unsigned int flags) QUIET(sync_file_range) {
    if (is_mocked("sync_file_range")) {
        return answer<int>(call_sync_file_range(fd, offset, nbytes, flags));
    }
    return __real_sync_file_range(fd, offset, nbytes, flags);
}

// int syncfs(int fd);
MockActualCall& call_syncfs(int fd) {
    return mock().actualCall("syncfs")
        .withParameter("fd", plain(fd));
}
WRAPPED(syncfs);
int __wrap_syncfs(int fd) QUIET(syncfs) {
    if (is_mocked("syncfs")) {
        return answer<int>(call_syncfs(fd));
    }
    return __real_syncfs(fd);
}

// int sysinfo(struct sysinfo *info);
MockActualCall& call_sysinfo(struct sysinfo *info) {
    return mock().actualCall("sysinfo")
        .withOutputParameter("info", output(info));
}
WRAPPED(sysinfo);
int __wrap_sysinfo(struct sysinfo *info) QUIET(sysinfo) {
    if (is_mocked("sysinfo")) {
        return answer<int>(call_sysinfo(info));
    }
    return __real_sysinfo(info);
}

// ssize_t tee(int fd_in, int fd_out, size_t size, unsigned int flags);
MockActualCall& call_tee(int fd_in, int fd_out, size_t size, unsigned int flags) {
    return mock().actualCall("tee")
        .withParameter("fd_in", plain(fd_in))
        .withParameter("fd_out", plain(fd_out))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
WRAPPED(tee);
ssize_t __wrap_tee(int fd_in, int fd_out, size_t size, unsigned int flags) QUIET(tee) {
    if (is_mocked("tee")) {
        return answer<ssize_t>(call_tee(fd_in, fd_out, size, flags));
    }
    return __real_tee(fd_in, fd_out, size, flags);
}

#if __GLIBC_PREREQ(2, 30)
// int tgkill(pid_t tgid, pid_t tid, int sig);
MockActualCall& call_tgkill(pid_t tgid, pid_t tid, int sig) {
    return mock().actualCall("tgkill")
        .withParameter("tgid", plain(tgid))
        .withParameter("tid", plain(tid))
        .withParameter("sig", plain(sig));
}
WRAPPED(tgkill);
int __wrap_tgkill(pid_t tgid, pid_t tid, int sig) QUIET(tgkill) {
    if (is_mocked("tgkill")) {
        return answer<int>(call_tgkill(tgid, tid, sig));
    }
    return __real_tgkill(tgid, tid, sig);
}
#endif

// time_t time(time_t *tloc);
MockActualCall& call_time(time_t *tloc) {
    return mock().actualCall("time")
        .withOutputParameter("tloc", output(tloc));
}
WRAPPED(time);
time_t __wrap_time(time_t *tloc) QUIET(time) {
    if (is_mocked("time")) {
        return answer<time_t>(call_time(tloc));
    }
    return __real_time(tloc);
}

// int timer_create(clockid_t clockid, struct sigevent *sevp /* in */, timer_t *timerid);
MockActualCall& call_timer_create(clockid_t clockid, struct sigevent *sevp, timer_t *timerid) {
    return mock().actualCall("timer_create")
        .withParameter("clockid", plain(clockid))
        .withParameter("sevp", bytes(sevp), sevp == nullptr ? 0 : size_of(sevp))
        .withOutputParameter("timerid", output(timerid));
}
WRAPPED(timer_create);
int __wrap_timer_create(clockid_t clockid, struct sigevent *sevp, timer_t *timerid) QUIET(timer_create) {
    if (is_mocked("timer_create")) {
        return answer<int>(call_timer_create(clockid, sevp, timerid));
    }
    return __real_timer_create(clockid, sevp, timerid);
}

// int timer_delete(timer_t timerid);
MockActualCall& call_timer_delete(timer_t timerid) {
    return mock().actualCall("timer_delete")
        .withParameter("timerid", plain(timerid));
}
WRAPPED(timer_delete);
int __wrap_timer_delete(timer_t timerid) QUIET(timer_delete) {
    if (is_mocked("timer_delete")) {
        return answer<int>(call_timer_delete(timerid));
    }
    return __real_timer_delete(timerid);
}

// int timer_getoverrun(timer_t timerid);
MockActualCall& call_timer_getoverrun(timer_t timerid) {
    return mock().actualCall("timer_getoverrun")
        .withParameter("timerid", plain(timerid));
}
WRAPPED(timer_getoverrun);
int __wrap_timer_getoverrun(timer_t timerid) QUIET(timer_getoverrun) {
    if (is_mocked("timer_getoverrun")) {
        return answer<int>(call_timer_getoverrun(timerid));
    }
    return __real_timer_getoverrun(timerid);
}

// int timer_gettime(timer_t timerid, struct itimerspec *curr_value);
MockActualCall& call_timer_gettime(timer_t timerid, struct itimerspec *curr_value) {
    return mock().actualCall("timer_gettime")
        .withParameter("timerid", plain(timerid))
        .withOutputParameter("curr_value", output(curr_value));
}
WRAPPED(timer_gettime);
int __wrap_timer_gettime(timer_t timerid, struct itimerspec *curr_value) QUIET(timer_gettime) {
    if (is_mocked("timer_gettime")) {
        return answer<int>(call_timer_gettime(timerid, curr_value));
    }
    return __real_timer_gettime(timerid, curr_value);
}

// int timer_settime(timer_t timerid, int flags, const struct itimerspec *new_value, struct itimerspec *old_value);
MockActualCall& call_timer_settime(timer_t timerid, int flags, const struct itimerspec *new_value, struct itimerspec *old_value) {
    return mock().actualCall("timer_settime")
        .withParameter("timerid", plain(timerid))
        .withParameter("flags", plain(flags))
        .withParameter("new_value", bytes(new_value), new_value == nullptr ? 0 : size_of(new_value))
        .withOutputParameter("old_value", output(old_value));
}
WRAPPED(timer_settime);
int __wrap_timer_settime(timer_t timerid, int flags, const struct itimerspec *new_value, struct itimerspec *old_value) QUIET(timer_settime) {
    if (is_mocked("timer_settime")) {
        return answer<int>(call_timer_settime(timerid, flags, new_value, old_value));
    }
    return __real_timer_settime(timerid, flags, new_value, old_value);
}

// int timerfd_create(int clockid, int flags);
MockActualCall& call_timerfd_create(int clockid, int flags) {
    return mock().actualCall("timerfd_create")
        .withParameter("clockid", plain(clockid))
        .withParameter("flags", plain(flags));
}
WRAPPED(timerfd_create);
int __wrap_timerfd_create(int clockid, int flags) QUIET(timerfd_create) {
    if (is_mocked("timerfd_create")) {
        return answer<int>(call_timerfd_create(clockid, flags));
    }
    return __real_timerfd_create(clockid, flags);
}

// int timerfd_gettime(int fd, struct itimerspec *curr_value);
MockActualCall& call_timerfd_gettime(int fd, struct itimerspec *curr_value) {
    return mock().actualCall("timerfd_gettime")
        .withParameter("fd", plain(fd))
        .withOutputParameter("curr_value", output(curr_value));
}
WRAPPED(timerfd_gettime);
int __wrap_timerfd_gettime(int fd, struct itimerspec *curr_value) QUIET(timerfd_gettime) {
    if (is_mocked("timerfd_gettime")) {
        return answer<int>(call_timerfd_gettime(fd, curr_value));
    }
    return __real_timerfd_gettime(fd, curr_value);
}

// int timerfd_settime(int fd, int flags, const struct itimerspec *new_value, struct itimerspec *old_value);
MockActualCall& call_timerfd_settime(int fd, int flags, const struct itimerspec *new_value, struct itimerspec *old_value) {
    return mock().actualCall("timerfd_settime")
        .withParameter("fd", plain(fd))
        .withParameter("flags", plain(flags))
        .withParameter("new_value", bytes(new_value), new_value == nullptr ? 0 : size_of(new_value))
        .withOutputParameter("old_value", output(old_value));
}
WRAPPED(timerfd_settime);
int __wrap_timerfd_settime(int fd, int flags, const struct itimerspec *new_value, struct itimerspec *old_value) QUIET(timerfd_settime) {
    if (is_mocked("timerfd_settime")) {
        return answer<int>(call_timerfd_settime(fd, flags, new_value, old_value));
    }
    return __real_timerfd_settime(fd, flags, new_value, old_value);
}

// clock_t times(struct tms *buf);
MockActualCall& call_times(struct tms *buf) {
    return mock().actualCall("times")
        .withOutputParameter("buf", output(buf));
}
WRAPPED(times);
clock_t __wrap_times(struct tms *buf) QUIET(times) {
    if (is_mocked("times")) {
        return answer<clock_t>(call_times(buf));
    }
    return __real_times(buf);
}

// int truncate(const char *path, off_t length);
MockActualCall& call_truncate(const char *path, off_t length) {
    return mock().actualCall("truncate")
        .withParameter("path", path)
        .withParameter("length", plain(length));
}
WRAPPED(truncate);
int __wrap_truncate(const char *path, off_t length) QUIET(truncate) {
    if (is_mocked("truncate")) {
        return answer<int>(call_truncate(path, length));
    }
    return __real_truncate(path, length);
}

// mode_t umask(mode_t mask);
MockActualCall& call_umask(mode_t mask) {
    return mock().actualCall("umask")
        .withParameter("mask", plain(mask));
}
WRAPPED(umask);
mode_t __wrap_umask(mode_t mask) QUIET(umask) {
    if (is_mocked("umask")) {
        return answer<mode_t>(call_umask(mask));
    }
    return __real_umask(mask);
}

// int umount(const char *target);
MockActualCall& call_umount(const char *target) {
    return mock().actualCall("umount")
        .withParameter("target", target);
}
WRAPPED(umount);
int __wrap_umount(const char *target) QUIET(umount) {
    if (is_mocked("umount")) {
        return answer<int>(call_umount(target));
    }
    return __real_umount(target);
}

// int umount2(const char *target, int flags);
MockActualCall& call_umount2(const char *target, int flags) {
    return mock().actualCall("umount2")
        .withParameter("target", target)
        .withParameter("flags", plain(flags));
}
WRAPPED(umount2);
int __wrap_umount2(const char *target, int flags) QUIET(umount2) {
    if (is_mocked("umount2")) {
        return answer<int>(call_umount2(target, flags));
    }
    return __real_umount2(target, flags);
}

// int uname(struct utsname *buf);
MockActualCall& call_uname(struct utsname *buf) {
    return mock().actualCall("uname")
        .withOutputParameter("buf", output(buf));
}
WRAPPED(uname);
int __wrap_uname(struct utsname *buf) QUIET(uname) {
    if (is_mocked("uname")) {
        return answer<int>(call_uname(buf));
    }
    return __real_uname(buf);
}

// int unlink(const char *path);
MockActualCall& call_unlink(const char *path) {
    return mock().actualCall("unlink")
        .withParameter("path", path);
}
WRAPPED(unlink);
int __wrap_unlink(const char *path) QUIET(unlink) {
    if (is_mocked("unlink")) {
        return answer<int>(call_unlink(path));
    }
    return __real_unlink(path);
}

// int unlinkat(int dirfd, const char *path, int flags);
MockActualCall& call_unlinkat(int dirfd, const char *path, int flags) {
    return mock().actualCall("unlinkat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags));
}
WRAPPED(unlinkat);
int __wrap_unlinkat(int dirfd, const char *path, int flags) QUIET(unlinkat) {
    if (is_mocked("unlinkat")) {
        return answer<int>(call_unlinkat(dirfd, path, flags));
    }
    return __real_unlinkat(dirfd, path, flags);
}

// int unshare(int flags);
MockActualCall& call_unshare(int flags) {
    return mock().actualCall("unshare")
        .withParameter("flags", plain(flags));
}
WRAPPED(unshare);
int __wrap_unshare(int flags) QUIET(unshare) {
    if (is_mocked("unshare")) {
        return answer<int>(call_unshare(flags));
    }
    return __real_unshare(flags);
}

// int utime(const char *path, const struct utimbuf *times);
MockActualCall& call_utime(const char *path, const struct utimbuf *times) {
    return mock().actualCall("utime")
        .withParameter("path", path)
        .withParameter("times", bytes(times), times == nullptr ? 0 : size_of(times));
}
WRAPPED(utime);
int __wrap_utime(const char *path, const struct utimbuf *times) QUIET(utime) {
    if (is_mocked("utime")) {
        return answer<int>(call_utime(path, times));
    }
    return __real_utime(path, times);
}

// int utimensat(int dirfd, const char *path, const struct timespec times[2], int flags);
MockActualCall& call_utimensat(int dirfd, const char *path, const struct timespec *times, int flags) {
    return mock().actualCall("utimensat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("times", bytes(times), times == nullptr ? 0 : 2 * sizeof(*times))
        .withParameter("flags", plain(flags));
}
WRAPPED(utimensat);
int __wrap_utimensat(int dirfd, const char *path, const struct timespec *times, int flags) QUIET(utimensat) {
    if (is_mocked("utimensat")) {
        return answer<int>(call_utimensat(dirfd, path, times, flags));
    }
    return __real_utimensat(dirfd, path, times, flags);
}

// int utimes(const char *path, const struct timeval times[2]);
MockActualCall& call_utimes(const char *path, const struct timeval *times) {
    return mock().actualCall("utimes")
        .withParameter("path", path)
        .withParameter("times", bytes(times), times == nullptr ? 0 : 2 * sizeof(*times));
}
WRAPPED(utimes);
int __wrap_utimes(const char *path, const struct timeval *times) QUIET(utimes) {
    if (is_mocked("utimes")) {
        return answer<int>(call_utimes(path, times));
    }
    return __real_utimes(path, times);
}

// int vhangup(void);
MockActualCall& call_vhangup() {
    return mock().actualCall("vhangup");
}
WRAPPED(vhangup);
int __wrap_vhangup() QUIET(vhangup) {
    if (is_mocked("vhangup")) {
        return answer<int>(call_vhangup());
    }
    return __real_vhangup();
}

// ssize_t vmsplice(int fd, const struct iovec iov[nr_segs], size_t nr_segs, unsigned int flags);
MockActualCall& call_vmsplice(int fd, const struct iovec *iov, size_t nr_segs, unsigned int flags) {
    return mock().actualCall("vmsplice")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : nr_segs * sizeof(*iov))
        .withParameter("nr_segs", plain(nr_segs))
        .withParameter("flags", plain(flags));
}
WRAPPED(vmsplice);
ssize_t __wrap_vmsplice(int fd, const struct iovec *iov, size_t nr_segs, unsigned int flags) QUIET(vmsplice) {
    if (is_mocked("vmsplice")) {
        return answer<ssize_t>(call_vmsplice(fd, iov, nr_segs, flags));
    }
    return __real_vmsplice(fd, iov, nr_segs, flags);
}

// pid_t wait(int *wstatus);
MockActualCall& call_wait(int *wstatus) {
    return mock().actualCall("wait")
        .withOutputParameter("wstatus", output(wstatus));
}
WRAPPED(wait);
pid_t __wrap_wait(int *wstatus) QUIET(wait) {
    if (is_mocked("wait")) {
        return answer<pid_t>(call_wait(wstatus));
    }
    return __real_wait(wstatus);
}

// pid_t wait3(int *wstatus, int options, struct rusage *rusage);
MockActualCall& call_wait3(int *wstatus, int options, struct rusage *rusage) {
    return mock().actualCall("wait3")
        .withOutputParameter("wstatus", output(wstatus))
        .withParameter("options", plain(options))
        .withOutputParameter("rusage", output(rusage));
}
WRAPPED(wait3);
pid_t __wrap_wait3(int *wstatus, int options, struct rusage *rusage) QUIET(wait3) {
    if (is_mocked("wait3")) {
        return answer<pid_t>(call_wait3(wstatus, options, rusage));
    }
    return __real_wait3(wstatus, options, rusage);
}

// pid_t wait4(pid_t pid, int *wstatus, int options, struct rusage *rusage);
MockActualCall& call_wait4(pid_t pid, int *wstatus, int options, struct rusage *rusage) {
    return mock().actualCall("wait4")
        .withParameter("pid", plain(pid))
        .withOutputParameter("wstatus", output(wstatus))
        .withParameter("options", plain(options))
        .withOutputParameter("rusage", output(rusage));
}
WRAPPED(wait4);
pid_t __wrap_wait4(pid_t pid, int *wstatus, int options, struct rusage *rusage) QUIET(wait4) {
    if (is_mocked("wait4")) {
        return answer<pid_t>(call_wait4(pid, wstatus, options, rusage));
    }
    return __real_wait4(pid, wstatus, options, rusage);
}

// int waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options);
MockActualCall& call_waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options) {
    return mock().actualCall("waitid")
        .withParameter("idtype", plain(idtype))
        .withParameter("id", plain(id))
        .withOutputParameter("infop", output(infop))
        .withParameter("options", plain(options));
}
WRAPPED(waitid);
int __wrap_waitid(idtype_t idtype, id_t id, siginfo_t *infop, int options) QUIET(waitid) {
    if (is_mocked("waitid")) {
        return answer<int>(call_waitid(idtype, id, infop, options));
    }
    return __real_waitid(idtype, id, infop, options);
}

// pid_t waitpid(pid_t pid, int *wstatus, int options);
MockActualCall& call_waitpid(pid_t pid, int *wstatus, int options) {
    return mock().actualCall("waitpid")
        .withParameter("pid", plain(pid))
        .withOutputParameter("wstatus", output(wstatus))
        .withParameter("options", plain(options));
}
WRAPPED(waitpid);
pid_t __wrap_waitpid(pid_t pid, int *wstatus, int options) QUIET(waitpid) {
    if (is_mocked("waitpid")) {
        return answer<pid_t>(call_waitpid(pid, wstatus, options));
    }
    return __real_waitpid(pid, wstatus, options);
}

// ssize_t write(int fd, const void buf[count], size_t count);
MockActualCall& call_write(int fd, const void *buf, size_t count) {
    return mock().actualCall("write")
        .withParameter("fd", plain(fd))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : count)
        .withParameter("count", plain(count));
}
WRAPPED(write);
ssize_t __wrap_write(int fd, const void *buf, size_t count) QUIET(write) {
    if (is_mocked("write")) {
        return answer<ssize_t>(call_write(fd, buf, count));
    }
    return __real_write(fd, buf, count);
}

// ssize_t writev(int fd, const struct iovec iov[iovcnt], int iovcnt);
MockActualCall& call_writev(int fd, const struct iovec *iov, int iovcnt) {
    return mock().actualCall("writev")
        .withParameter("fd", plain(fd))
        .withParameter("iov", bytes(iov), iov == nullptr ? 0 : iovcnt * sizeof(*iov))
        .withParameter("iovcnt", plain(iovcnt));
}
WRAPPED(writev);
ssize_t __wrap_writev(int fd, const struct iovec *iov, int iovcnt) QUIET(writev) {
    if (is_mocked("writev")) {
        return answer<ssize_t>(call_writev(fd, iov, iovcnt));
    }
    return __real_writev(fd, iov, iovcnt);
}

// Other names of the same functions: with 64-bit offsets, and as _FORTIFY_SOURCE calls them.
SAME(creat64, creat);
SAME(fallocate64, fallocate);
SAME(fcntl64, fcntl);
#if __GLIBC_PREREQ(2, 33)
SAME(fstat64, fstat);
#endif
#if __GLIBC_PREREQ(2, 33)
SAME(fstatat64, fstatat);
#endif
SAME(fstatfs64, fstatfs);
SAME(ftruncate64, ftruncate);
SAME(getrlimit64, getrlimit);
SAME(lseek64, lseek);
#if __GLIBC_PREREQ(2, 33)
SAME(lstat64, lstat);
#endif
SAME(mmap64, mmap);
SAME(open64, open);
SAME(openat64, openat);
SAME(posix_fadvise64, posix_fadvise);
SAME(pread64, pread);
SAME(prlimit64, prlimit);
SAME(pwrite64, pwrite);
SAME(preadv64, preadv);
SAME(pwritev64, pwritev);
SAME(sendfile64, sendfile);
SAME(setrlimit64, setrlimit);
#if __GLIBC_PREREQ(2, 33)
SAME(stat64, stat);
#endif
SAME(statfs64, statfs);
SAME(truncate64, truncate);
SAME(preadv64v2, preadv2);
SAME(pwritev64v2, pwritev2);
SAME(__open_2, open);
SAME(__open64_2, open);
SAME(__openat_2, openat);
SAME(__openat64_2, openat);
SAME(__mq_open_2, mq_open);
SAME(__read_chk, read);
SAME(__pread_chk, pread);
SAME(__pread64_chk, pread);
SAME(__readlink_chk, readlink);
SAME(__readlinkat_chk, readlinkat);
SAME(__getcwd_chk, getcwd);
SAME(__gethostname_chk, gethostname);
SAME(__getdomainname_chk, getdomainname);
SAME(__getgroups_chk, getgroups);
SAME(__poll_chk, poll);
SAME(__ppoll_chk, ppoll);
