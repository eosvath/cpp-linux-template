// SPDX-License-Identifier: Apache-2.0
// Made by tools/make_syscall_mocks.py from mocks/syscalls.def. Change those, not this.

#ifdef SYS_add_key
// key_serial_t add_key(const char *type, const char *description, const void payload[size], size_t size, key_serial_t keyring);
MockActualCall& syscall_add_key(const char *type, const char *description, const void *payload, size_t size, key_serial_t keyring) {
    return mock().actualCall("add_key")
        .withParameter("type", type)
        .withParameter("description", description)
        .withParameter("payload", bytes(payload), payload == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("keyring", plain(keyring));
}
#endif

#ifdef SYS_arch_prctl
// int arch_prctl(int op, unsigned long *addr /* address */);
MockActualCall& syscall_arch_prctl(int op, unsigned long *addr) {
    return mock().actualCall("arch_prctl")
        .withParameter("op", plain(op))
        .withParameter("addr", address(addr));
}
#endif

#ifdef SYS_bpf
// int bpf(int cmd, union bpf_attr *attr /* in, out: size bytes */, unsigned int size);
MockActualCall& syscall_bpf(int cmd, union bpf_attr *attr, unsigned int size) {
    return mock().actualCall("bpf")
        .withParameter("cmd", plain(cmd))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size)
        .withOutputParameter("attr", output(attr))
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_cachestat
// int cachestat(unsigned int fd, struct cachestat_range *cstat_range /* in: 16 bytes */, struct cachestat *cstat, unsigned int flags);
MockActualCall& syscall_cachestat(unsigned int fd, struct cachestat_range *cstat_range, struct cachestat *cstat, unsigned int flags) {
    return mock().actualCall("cachestat")
        .withParameter("fd", plain(fd))
        .withParameter("cstat_range", bytes(cstat_range), cstat_range == nullptr ? 0 : 16)
        .withOutputParameter("cstat", output(cstat))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_capget
// int capget(cap_user_header_t hdrp /* in, out */, cap_user_data_t datap /* out */);
MockActualCall& syscall_capget(cap_user_header_t hdrp, cap_user_data_t datap) {
    return mock().actualCall("capget")
        .withParameter("hdrp", bytes(hdrp), hdrp == nullptr ? 0 : size_of(hdrp))
        .withOutputParameter("hdrp", output(hdrp))
        .withOutputParameter("datap", output(datap));
}
#endif

#ifdef SYS_capset
// int capset(cap_user_header_t hdrp /* in */, const cap_user_data_t datap /* in */);
MockActualCall& syscall_capset(cap_user_header_t hdrp, const cap_user_data_t datap) {
    return mock().actualCall("capset")
        .withParameter("hdrp", bytes(hdrp), hdrp == nullptr ? 0 : size_of(hdrp))
        .withParameter("datap", bytes(datap), datap == nullptr ? 0 : size_of(datap));
}
#endif

#ifdef SYS_clone
// int clone(unsigned long flags, void *stack, int *parent_tid /* address */, int *child_tid /* address */, unsigned long tls);
MockActualCall& syscall_clone(unsigned long flags, void *stack, int *parent_tid, int *child_tid, unsigned long tls) {
    return mock().actualCall("clone")
        .withParameter("flags", plain(flags))
        .withParameter("stack", address(stack))
        .withParameter("parent_tid", address(parent_tid))
        .withParameter("child_tid", address(child_tid))
        .withParameter("tls", plain(tls));
}
#endif

#ifdef SYS_clone3
// long clone3(struct clone_args *cl_args /* in: size bytes */, size_t size);
MockActualCall& syscall_clone3(struct clone_args *cl_args, size_t size) {
    return mock().actualCall("clone3")
        .withParameter("cl_args", bytes(cl_args), cl_args == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_close_range
// int close_range(unsigned int first, unsigned int last, int flags);
MockActualCall& syscall_close_range(unsigned int first, unsigned int last, int flags) {
    return mock().actualCall("close_range")
        .withParameter("first", plain(first))
        .withParameter("last", plain(last))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_delete_module
// int delete_module(const char *name, unsigned int flags);
MockActualCall& syscall_delete_module(const char *name, unsigned int flags) {
    return mock().actualCall("delete_module")
        .withParameter("name", name)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_epoll_pwait2
// int epoll_pwait2(int epfd, struct epoll_event events[n], int n, const struct timespec *timeout, const sigset_t *sigmask);
MockActualCall& syscall_epoll_pwait2(int epfd, struct epoll_event *events, int n, const struct timespec *timeout, const sigset_t *sigmask) {
    return mock().actualCall("epoll_pwait2")
        .withParameter("epfd", plain(epfd))
        .withOutputParameter("events", output(events))
        .withParameter("n", plain(n))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("sigmask", bytes(sigmask), sigmask == nullptr ? 0 : size_of(sigmask));
}
#endif

#ifdef SYS_eventfd
// int eventfd(unsigned int count);
MockActualCall& syscall_eventfd(unsigned int count) {
    return mock().actualCall("eventfd")
        .withParameter("count", plain(count));
}
#endif

#ifdef SYS_eventfd2
// int eventfd2(unsigned int count, int flags);
MockActualCall& syscall_eventfd2(unsigned int count, int flags) {
    return mock().actualCall("eventfd2")
        .withParameter("count", plain(count))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_execveat
// int execveat(int dirfd, const char *path, char *const argv[], char *const envp[], int flags);
MockActualCall& syscall_execveat(int dirfd, const char *path, char *const *argv, char *const *envp, int flags) {
    return mock().actualCall("execveat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameterOfType("char *const []", "argv", argv)
        .withParameterOfType("char *const []", "envp", envp)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_exit
// void exit(int error_code);
MockActualCall& syscall_exit(int error_code) {
    return mock().actualCall("exit")
        .withParameter("error_code", plain(error_code));
}
#endif

#ifdef SYS_exit_group
// void exit_group(int status);
MockActualCall& syscall_exit_group(int status) {
    return mock().actualCall("exit_group")
        .withParameter("status", plain(status));
}
#endif

#ifdef SYS_faccessat2
// int faccessat2(int dirfd, const char *path, int mode, int flags);
MockActualCall& syscall_faccessat2(int dirfd, const char *path, int mode, int flags) {
    return mock().actualCall("faccessat2")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_fadvise64
// int fadvise64(int fd, off_t offset, size_t len, int advice);
MockActualCall& syscall_fadvise64(int fd, off_t offset, size_t len, int advice) {
    return mock().actualCall("fadvise64")
        .withParameter("fd", plain(fd))
        .withParameter("offset", plain(offset))
        .withParameter("len", plain(len))
        .withParameter("advice", plain(advice));
}
#endif

#ifdef SYS_fchmodat2
// int fchmodat2(int dfd, const char *filename, mode_t mode, unsigned int flags);
MockActualCall& syscall_fchmodat2(int dfd, const char *filename, mode_t mode, unsigned int flags) {
    return mock().actualCall("fchmodat2")
        .withParameter("dfd", plain(dfd))
        .withParameter("filename", filename)
        .withParameter("mode", plain(mode))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_fcntl
// int fcntl(int fd, int op, unsigned long arg);
MockActualCall& syscall_fcntl(int fd, int op, unsigned long arg) {
    return mock().actualCall("fcntl")
        .withParameter("fd", plain(fd))
        .withParameter("op", plain(op))
        .withParameter("arg", plain(arg));
}
#endif

#ifdef SYS_file_getattr
// int file_getattr(int dfd, const char *filename, struct file_attr *ufattr, size_t usize, unsigned int at_flags);
MockActualCall& syscall_file_getattr(int dfd, const char *filename, struct file_attr *ufattr, size_t usize, unsigned int at_flags) {
    return mock().actualCall("file_getattr")
        .withParameter("dfd", plain(dfd))
        .withParameter("filename", filename)
        .withOutputParameter("ufattr", output(ufattr))
        .withParameter("usize", plain(usize))
        .withParameter("at_flags", plain(at_flags));
}
#endif

#ifdef SYS_file_setattr
// int file_setattr(int dfd, const char *filename, const struct file_attr *ufattr /* in: usize bytes */, size_t usize, unsigned int at_flags);
MockActualCall& syscall_file_setattr(int dfd, const char *filename, const struct file_attr *ufattr, size_t usize, unsigned int at_flags) {
    return mock().actualCall("file_setattr")
        .withParameter("dfd", plain(dfd))
        .withParameter("filename", filename)
        .withParameter("ufattr", bytes(ufattr), ufattr == nullptr ? 0 : usize)
        .withParameter("usize", plain(usize))
        .withParameter("at_flags", plain(at_flags));
}
#endif

#ifdef SYS_finit_module
// int finit_module(int fd, const char *param_values, int flags);
MockActualCall& syscall_finit_module(int fd, const char *param_values, int flags) {
    return mock().actualCall("finit_module")
        .withParameter("fd", plain(fd))
        .withParameter("param_values", param_values)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_fsconfig
// int fsconfig(int fd, unsigned int cmd, const char *key, const void *value, int aux);
MockActualCall& syscall_fsconfig(int fd, unsigned int cmd, const char *key, const void *value, int aux) {
    return mock().actualCall("fsconfig")
        .withParameter("fd", plain(fd))
        .withParameter("cmd", plain(cmd))
        .withParameter("key", key)
        .withParameter("value", address(value))
        .withParameter("aux", plain(aux));
}
#endif

#ifdef SYS_fsmount
// int fsmount(int fsfd, unsigned int flags, unsigned int attr_flags);
MockActualCall& syscall_fsmount(int fsfd, unsigned int flags, unsigned int attr_flags) {
    return mock().actualCall("fsmount")
        .withParameter("fsfd", plain(fsfd))
        .withParameter("flags", plain(flags))
        .withParameter("attr_flags", plain(attr_flags));
}
#endif

#ifdef SYS_fsopen
// int fsopen(const char *fsname, unsigned int flags);
MockActualCall& syscall_fsopen(const char *fsname, unsigned int flags) {
    return mock().actualCall("fsopen")
        .withParameter("fsname", fsname)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_fspick
// int fspick(int dirfd, const char *path, unsigned int flags);
MockActualCall& syscall_fspick(int dirfd, const char *path, unsigned int flags) {
    return mock().actualCall("fspick")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_fstat
// int fstat(int fd, struct stat *statbuf);
MockActualCall& syscall_fstat(int fd, struct stat *statbuf) {
    return mock().actualCall("fstat")
        .withParameter("fd", plain(fd))
        .withOutputParameter("statbuf", output(statbuf));
}
#endif

#ifdef SYS_futex
// long futex(uint32_t *uaddr /* address */, int op, uint32_t val, const struct timespec *timeout, uint32_t *uaddr2 /* address */, uint32_t val3);
MockActualCall& syscall_futex(uint32_t *uaddr, int op, uint32_t val, const struct timespec *timeout, uint32_t *uaddr2, uint32_t val3) {
    return mock().actualCall("futex")
        .withParameter("uaddr", address(uaddr))
        .withParameter("op", plain(op))
        .withParameter("val", plain(val))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("uaddr2", address(uaddr2))
        .withParameter("val3", plain(val3));
}
#endif

#ifdef SYS_futex_requeue
// int futex_requeue(const struct futex_waitv waiters[2], unsigned int flags, int nr_wake, int nr_requeue);
MockActualCall& syscall_futex_requeue(const struct futex_waitv *waiters, unsigned int flags, int nr_wake, int nr_requeue) {
    return mock().actualCall("futex_requeue")
        .withParameter("waiters", bytes(waiters), waiters == nullptr ? 0 : 2 * sizeof(*waiters))
        .withParameter("flags", plain(flags))
        .withParameter("nr_wake", plain(nr_wake))
        .withParameter("nr_requeue", plain(nr_requeue));
}
#endif

#ifdef SYS_futex_wait
// int futex_wait(void *uaddr, unsigned long val, unsigned long mask, unsigned int flags, const struct __kernel_timespec *timeout, clockid_t clockid);
MockActualCall& syscall_futex_wait(void *uaddr, unsigned long val, unsigned long mask, unsigned int flags, const struct __kernel_timespec *timeout, clockid_t clockid) {
    return mock().actualCall("futex_wait")
        .withParameter("uaddr", address(uaddr))
        .withParameter("val", plain(val))
        .withParameter("mask", plain(mask))
        .withParameter("flags", plain(flags))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("clockid", plain(clockid));
}
#endif

#ifdef SYS_futex_waitv
// int futex_waitv(const struct futex_waitv waiters[nr_futexes], unsigned int nr_futexes, unsigned int flags, const struct __kernel_timespec *timeout, clockid_t clockid);
MockActualCall& syscall_futex_waitv(const struct futex_waitv *waiters, unsigned int nr_futexes, unsigned int flags, const struct __kernel_timespec *timeout, clockid_t clockid) {
    return mock().actualCall("futex_waitv")
        .withParameter("waiters", bytes(waiters), waiters == nullptr ? 0 : nr_futexes * sizeof(*waiters))
        .withParameter("nr_futexes", plain(nr_futexes))
        .withParameter("flags", plain(flags))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("clockid", plain(clockid));
}
#endif

#ifdef SYS_futex_wake
// int futex_wake(void *uaddr, unsigned long mask, int nr, unsigned int flags);
MockActualCall& syscall_futex_wake(void *uaddr, unsigned long mask, int nr, unsigned int flags) {
    return mock().actualCall("futex_wake")
        .withParameter("uaddr", address(uaddr))
        .withParameter("mask", plain(mask))
        .withParameter("nr", plain(nr))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_get_mempolicy
// long get_mempolicy(int *mode, unsigned long nodemask[longs(maxnode)], unsigned long maxnode, void *addr, unsigned long flags);
MockActualCall& syscall_get_mempolicy(int *mode, unsigned long *nodemask, unsigned long maxnode, void *addr, unsigned long flags) {
    return mock().actualCall("get_mempolicy")
        .withOutputParameter("mode", output(mode))
        .withOutputParameter("nodemask", output(nodemask))
        .withParameter("maxnode", plain(maxnode))
        .withParameter("addr", address(addr))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_get_robust_list
// long get_robust_list(int pid, struct robust_list_head **head_ptr, size_t *sizep);
MockActualCall& syscall_get_robust_list(int pid, struct robust_list_head **head_ptr, size_t *sizep) {
    return mock().actualCall("get_robust_list")
        .withParameter("pid", plain(pid))
        .withOutputParameter("head_ptr", output(head_ptr))
        .withOutputParameter("sizep", output(sizep));
}
#endif

#ifdef SYS_get_thread_area
// int get_thread_area(void);
MockActualCall& syscall_get_thread_area() {
    return mock().actualCall("get_thread_area");
}
#endif

#ifdef SYS_getdents
// long getdents(unsigned int fd, struct linux_dirent *dirp, unsigned int count);
MockActualCall& syscall_getdents(unsigned int fd, struct linux_dirent *dirp, unsigned int count) {
    return mock().actualCall("getdents")
        .withParameter("fd", plain(fd))
        .withOutputParameter("dirp", output(dirp))
        .withParameter("count", plain(count));
}
#endif

#ifdef SYS_getdents64
// ssize_t getdents64(int fd, void dirp[count], size_t count);
MockActualCall& syscall_getdents64(int fd, void *dirp, size_t count) {
    return mock().actualCall("getdents64")
        .withParameter("fd", plain(fd))
        .withOutputParameter("dirp", output(dirp))
        .withParameter("count", plain(count));
}
#endif

#ifdef SYS_gettid
// pid_t gettid(void);
MockActualCall& syscall_gettid() {
    return mock().actualCall("gettid");
}
#endif

#ifdef SYS_getxattrat
// int getxattrat(int dfd, const char *pathname, unsigned int at_flags, const char *name, struct xattr_args *uargs /* in: usize bytes */, size_t usize);
MockActualCall& syscall_getxattrat(int dfd, const char *pathname, unsigned int at_flags, const char *name, struct xattr_args *uargs, size_t usize) {
    return mock().actualCall("getxattrat")
        .withParameter("dfd", plain(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", plain(at_flags))
        .withParameter("name", name)
        .withParameter("uargs", bytes(uargs), uargs == nullptr ? 0 : usize)
        .withParameter("usize", plain(usize));
}
#endif

#ifdef SYS_init_module
// int init_module(void module_image[size] /* in */, unsigned long size, const char *param_values);
MockActualCall& syscall_init_module(void *module_image, unsigned long size, const char *param_values) {
    return mock().actualCall("init_module")
        .withParameter("module_image", bytes(module_image), module_image == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("param_values", param_values);
}
#endif

#ifdef SYS_io_cancel
// int io_cancel(aio_context_t ctx_id, struct iocb *iocb /* in */, struct io_event *result);
MockActualCall& syscall_io_cancel(aio_context_t ctx_id, struct iocb *iocb, struct io_event *result) {
    return mock().actualCall("io_cancel")
        .withParameter("ctx_id", plain(ctx_id))
        .withParameter("iocb", bytes(iocb), iocb == nullptr ? 0 : size_of(iocb))
        .withOutputParameter("result", output(result));
}
#endif

#ifdef SYS_io_destroy
// int io_destroy(aio_context_t ctx_id);
MockActualCall& syscall_io_destroy(aio_context_t ctx_id) {
    return mock().actualCall("io_destroy")
        .withParameter("ctx_id", plain(ctx_id));
}
#endif

#ifdef SYS_io_getevents
// int io_getevents(aio_context_t ctx_id, long min_nr, long nr, struct io_event *events, struct timespec *timeout /* in */);
MockActualCall& syscall_io_getevents(aio_context_t ctx_id, long min_nr, long nr, struct io_event *events, struct timespec *timeout) {
    return mock().actualCall("io_getevents")
        .withParameter("ctx_id", plain(ctx_id))
        .withParameter("min_nr", plain(min_nr))
        .withParameter("nr", plain(nr))
        .withOutputParameter("events", output(events))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout));
}
#endif

#ifdef SYS_io_pgetevents
// int io_pgetevents(aio_context_t ctx_id, long min_nr, long nr, struct io_event *events, struct __kernel_timespec *timeout /* in */, const struct __aio_sigset *usig /* address */);
MockActualCall& syscall_io_pgetevents(aio_context_t ctx_id, long min_nr, long nr, struct io_event *events, struct __kernel_timespec *timeout, const struct __aio_sigset *usig) {
    return mock().actualCall("io_pgetevents")
        .withParameter("ctx_id", plain(ctx_id))
        .withParameter("min_nr", plain(min_nr))
        .withParameter("nr", plain(nr))
        .withOutputParameter("events", output(events))
        .withParameter("timeout", bytes(timeout), timeout == nullptr ? 0 : size_of(timeout))
        .withParameter("usig", address(usig));
}
#endif

#ifdef SYS_io_setup
// long io_setup(unsigned int nr_events, aio_context_t *ctx_idp);
MockActualCall& syscall_io_setup(unsigned int nr_events, aio_context_t *ctx_idp) {
    return mock().actualCall("io_setup")
        .withParameter("nr_events", plain(nr_events))
        .withOutputParameter("ctx_idp", output(ctx_idp));
}
#endif

#ifdef SYS_io_submit
// int io_submit(aio_context_t ctx_id, long nr, struct iocb *iocbpp[nr] /* in */);
MockActualCall& syscall_io_submit(aio_context_t ctx_id, long nr, struct iocb **iocbpp) {
    return mock().actualCall("io_submit")
        .withParameter("ctx_id", plain(ctx_id))
        .withParameter("nr", plain(nr))
        .withParameter("iocbpp", bytes(iocbpp), iocbpp == nullptr ? 0 : nr * sizeof(*iocbpp));
}
#endif

#ifdef SYS_io_uring_enter
// int io_uring_enter(unsigned int fd, uint32_t to_submit, uint32_t min_complete, uint32_t flags, const void *argp, size_t argsz);
MockActualCall& syscall_io_uring_enter(unsigned int fd, uint32_t to_submit, uint32_t min_complete, uint32_t flags, const void *argp, size_t argsz) {
    return mock().actualCall("io_uring_enter")
        .withParameter("fd", plain(fd))
        .withParameter("to_submit", plain(to_submit))
        .withParameter("min_complete", plain(min_complete))
        .withParameter("flags", plain(flags))
        .withParameter("argp", address(argp))
        .withParameter("argsz", plain(argsz));
}
#endif

#ifdef SYS_io_uring_register
// int io_uring_register(unsigned int fd, unsigned int opcode, void *arg, unsigned int nr_args);
MockActualCall& syscall_io_uring_register(unsigned int fd, unsigned int opcode, void *arg, unsigned int nr_args) {
    return mock().actualCall("io_uring_register")
        .withParameter("fd", plain(fd))
        .withParameter("opcode", plain(opcode))
        .withParameter("arg", address(arg))
        .withParameter("nr_args", plain(nr_args));
}
#endif

#ifdef SYS_io_uring_setup
// int io_uring_setup(uint32_t entries, struct io_uring_params *params /* in, out */);
MockActualCall& syscall_io_uring_setup(uint32_t entries, struct io_uring_params *params) {
    return mock().actualCall("io_uring_setup")
        .withParameter("entries", plain(entries))
        .withParameter("params", bytes(params), params == nullptr ? 0 : size_of(params))
        .withOutputParameter("params", output(params));
}
#endif

#ifdef SYS_ioctl
// int ioctl(int fd, unsigned int op, void *argp /* address, out */);
MockActualCall& syscall_ioctl(int fd, unsigned int op, void *argp) {
    return mock().actualCall("ioctl")
        .withParameter("fd", plain(fd))
        .withParameter("op", plain(op))
        .withParameter("argp", address(argp))
        .withOutputParameter("argp", output(argp));
}
#endif

#ifdef SYS_ioprio_get
// int ioprio_get(int which, int who);
MockActualCall& syscall_ioprio_get(int which, int who) {
    return mock().actualCall("ioprio_get")
        .withParameter("which", plain(which))
        .withParameter("who", plain(who));
}
#endif

#ifdef SYS_ioprio_set
// int ioprio_set(int which, int who, int ioprio);
MockActualCall& syscall_ioprio_set(int which, int who, int ioprio) {
    return mock().actualCall("ioprio_set")
        .withParameter("which", plain(which))
        .withParameter("who", plain(who))
        .withParameter("ioprio", plain(ioprio));
}
#endif

#ifdef SYS_kcmp
// int kcmp(pid_t pid1, pid_t pid2, int type, unsigned long idx1, unsigned long idx2);
MockActualCall& syscall_kcmp(pid_t pid1, pid_t pid2, int type, unsigned long idx1, unsigned long idx2) {
    return mock().actualCall("kcmp")
        .withParameter("pid1", plain(pid1))
        .withParameter("pid2", plain(pid2))
        .withParameter("type", plain(type))
        .withParameter("idx1", plain(idx1))
        .withParameter("idx2", plain(idx2));
}
#endif

#ifdef SYS_kexec_file_load
// long kexec_file_load(int kernel_fd, int initrd_fd, unsigned long cmdline_len, const char cmdline[cmdline_len], unsigned long flags);
MockActualCall& syscall_kexec_file_load(int kernel_fd, int initrd_fd, unsigned long cmdline_len, const char *cmdline, unsigned long flags) {
    return mock().actualCall("kexec_file_load")
        .withParameter("kernel_fd", plain(kernel_fd))
        .withParameter("initrd_fd", plain(initrd_fd))
        .withParameter("cmdline_len", plain(cmdline_len))
        .withParameter("cmdline", bytes(cmdline), cmdline == nullptr ? 0 : cmdline_len)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_kexec_load
// long kexec_load(unsigned long entry, unsigned long nr_segments, struct kexec_segment segments[nr_segments] /* in */, unsigned long flags);
MockActualCall& syscall_kexec_load(unsigned long entry, unsigned long nr_segments, struct kexec_segment *segments, unsigned long flags) {
    return mock().actualCall("kexec_load")
        .withParameter("entry", plain(entry))
        .withParameter("nr_segments", plain(nr_segments))
        .withParameter("segments", bytes(segments), segments == nullptr ? 0 : nr_segments * sizeof(*segments))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_keyctl
// long keyctl(int op, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5);
MockActualCall& syscall_keyctl(int op, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5) {
    return mock().actualCall("keyctl")
        .withParameter("op", plain(op))
        .withParameter("arg2", plain(arg2))
        .withParameter("arg3", plain(arg3))
        .withParameter("arg4", plain(arg4))
        .withParameter("arg5", plain(arg5));
}
#endif

#ifdef SYS_landlock_add_rule
// int landlock_add_rule(int ruleset_fd, enum landlock_rule_type rule_type, const void *rule_attr, uint32_t flags);
MockActualCall& syscall_landlock_add_rule(int ruleset_fd, enum landlock_rule_type rule_type, const void *rule_attr, uint32_t flags) {
    return mock().actualCall("landlock_add_rule")
        .withParameter("ruleset_fd", plain(ruleset_fd))
        .withParameter("rule_type", plain(rule_type))
        .withParameter("rule_attr", address(rule_attr))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_landlock_create_ruleset
// int landlock_create_ruleset(const struct landlock_ruleset_attr *attr /* in: size bytes */, size_t size, uint32_t flags);
MockActualCall& syscall_landlock_create_ruleset(const struct landlock_ruleset_attr *attr, size_t size, uint32_t flags) {
    return mock().actualCall("landlock_create_ruleset")
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_landlock_restrict_self
// int landlock_restrict_self(int ruleset_fd, uint32_t flags);
MockActualCall& syscall_landlock_restrict_self(int ruleset_fd, uint32_t flags) {
    return mock().actualCall("landlock_restrict_self")
        .withParameter("ruleset_fd", plain(ruleset_fd))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_listmount
// int listmount(struct mnt_id_req *req /* in: size_in(req) bytes */, uint64_t mnt_ids[n], size_t n, unsigned long flags);
MockActualCall& syscall_listmount(struct mnt_id_req *req, uint64_t *mnt_ids, size_t n, unsigned long flags) {
    return mock().actualCall("listmount")
        .withParameter("req", bytes(req), req == nullptr ? 0 : size_in(req))
        .withOutputParameter("mnt_ids", output(mnt_ids))
        .withParameter("n", plain(n))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_listns
// int listns(const struct ns_id_req *req /* in: size_in(req) bytes */, uint64_t *ns_ids, size_t nr_ns_ids, unsigned int flags);
MockActualCall& syscall_listns(const struct ns_id_req *req, uint64_t *ns_ids, size_t nr_ns_ids, unsigned int flags) {
    return mock().actualCall("listns")
        .withParameter("req", bytes(req), req == nullptr ? 0 : size_in(req))
        .withOutputParameter("ns_ids", output(ns_ids))
        .withParameter("nr_ns_ids", plain(nr_ns_ids))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_listxattrat
// int listxattrat(int dfd, const char *pathname, unsigned int at_flags, char *list, size_t size);
MockActualCall& syscall_listxattrat(int dfd, const char *pathname, unsigned int at_flags, char *list, size_t size) {
    return mock().actualCall("listxattrat")
        .withParameter("dfd", plain(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", plain(at_flags))
        .withOutputParameter("list", output(list))
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_lookup_dcookie
// int lookup_dcookie(uint64_t cookie, char buffer[size], size_t size);
MockActualCall& syscall_lookup_dcookie(uint64_t cookie, char *buffer, size_t size) {
    return mock().actualCall("lookup_dcookie")
        .withParameter("cookie", plain(cookie))
        .withOutputParameter("buffer", output(buffer))
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_lsm_get_self_attr
// int lsm_get_self_attr(unsigned int attr, struct lsm_ctx *ctx, uint32_t *size /* in, out */, uint32_t flags);
MockActualCall& syscall_lsm_get_self_attr(unsigned int attr, struct lsm_ctx *ctx, uint32_t *size, uint32_t flags) {
    return mock().actualCall("lsm_get_self_attr")
        .withParameter("attr", plain(attr))
        .withOutputParameter("ctx", output(ctx))
        .withParameter("size", bytes(size), size == nullptr ? 0 : size_of(size))
        .withOutputParameter("size", output(size))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_lsm_list_modules
// int lsm_list_modules(uint64_t *ids, uint32_t *size /* in, out */, uint32_t flags);
MockActualCall& syscall_lsm_list_modules(uint64_t *ids, uint32_t *size, uint32_t flags) {
    return mock().actualCall("lsm_list_modules")
        .withOutputParameter("ids", output(ids))
        .withParameter("size", bytes(size), size == nullptr ? 0 : size_of(size))
        .withOutputParameter("size", output(size))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_lsm_set_self_attr
// int lsm_set_self_attr(unsigned int attr, const struct lsm_ctx *ctx /* in: size bytes */, uint32_t size, uint32_t flags);
MockActualCall& syscall_lsm_set_self_attr(unsigned int attr, const struct lsm_ctx *ctx, uint32_t size, uint32_t flags) {
    return mock().actualCall("lsm_set_self_attr")
        .withParameter("attr", plain(attr))
        .withParameter("ctx", bytes(ctx), ctx == nullptr ? 0 : size)
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_lstat
// int lstat(const char *path, struct stat *statbuf);
MockActualCall& syscall_lstat(const char *path, struct stat *statbuf) {
    return mock().actualCall("lstat")
        .withParameter("path", path)
        .withOutputParameter("statbuf", output(statbuf));
}
#endif

#ifdef SYS_map_shadow_stack
// long map_shadow_stack(unsigned long addr, unsigned long size, unsigned int flags);
MockActualCall& syscall_map_shadow_stack(unsigned long addr, unsigned long size, unsigned int flags) {
    return mock().actualCall("map_shadow_stack")
        .withParameter("addr", plain(addr))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_mbind
// long mbind(void *addr, unsigned long size, int mode, const unsigned long nodemask[longs(maxnode)], unsigned long maxnode, unsigned int flags);
MockActualCall& syscall_mbind(void *addr, unsigned long size, int mode, const unsigned long *nodemask, unsigned long maxnode, unsigned int flags) {
    return mock().actualCall("mbind")
        .withParameter("addr", address(addr))
        .withParameter("size", plain(size))
        .withParameter("mode", plain(mode))
        .withParameter("nodemask", bytes(nodemask), nodemask == nullptr ? 0 : longs(maxnode) * sizeof(*nodemask))
        .withParameter("maxnode", plain(maxnode))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_membarrier
// int membarrier(int cmd, unsigned int flags, int cpu_id);
MockActualCall& syscall_membarrier(int cmd, unsigned int flags, int cpu_id) {
    return mock().actualCall("membarrier")
        .withParameter("cmd", plain(cmd))
        .withParameter("flags", plain(flags))
        .withParameter("cpu_id", plain(cpu_id));
}
#endif

#ifdef SYS_memfd_secret
// int memfd_secret(unsigned int flags);
MockActualCall& syscall_memfd_secret(unsigned int flags) {
    return mock().actualCall("memfd_secret")
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_migrate_pages
// long migrate_pages(int pid, unsigned long maxnode, const unsigned long old_nodes[longs(maxnode)], const unsigned long new_nodes[longs(maxnode)]);
MockActualCall& syscall_migrate_pages(int pid, unsigned long maxnode, const unsigned long *old_nodes, const unsigned long *new_nodes) {
    return mock().actualCall("migrate_pages")
        .withParameter("pid", plain(pid))
        .withParameter("maxnode", plain(maxnode))
        .withParameter("old_nodes", bytes(old_nodes), old_nodes == nullptr ? 0 : longs(maxnode) * sizeof(*old_nodes))
        .withParameter("new_nodes", bytes(new_nodes), new_nodes == nullptr ? 0 : longs(maxnode) * sizeof(*new_nodes));
}
#endif

#ifdef SYS_mknod
// int mknod(const char *path, mode_t mode, dev_t dev);
MockActualCall& syscall_mknod(const char *path, mode_t mode, dev_t dev) {
    return mock().actualCall("mknod")
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("dev", plain(dev));
}
#endif

#ifdef SYS_mknodat
// int mknodat(int dirfd, const char *path, mode_t mode, dev_t dev);
MockActualCall& syscall_mknodat(int dirfd, const char *path, mode_t mode, dev_t dev) {
    return mock().actualCall("mknodat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("mode", plain(mode))
        .withParameter("dev", plain(dev));
}
#endif

#ifdef SYS_modify_ldt
// int modify_ldt(int func, void ptr[bytecount] /* in, out */, unsigned long bytecount);
MockActualCall& syscall_modify_ldt(int func, void *ptr, unsigned long bytecount) {
    return mock().actualCall("modify_ldt")
        .withParameter("func", plain(func))
        .withParameter("ptr", bytes(ptr), ptr == nullptr ? 0 : bytecount)
        .withOutputParameter("ptr", output(ptr))
        .withParameter("bytecount", plain(bytecount));
}
#endif

#ifdef SYS_mount_setattr
// int mount_setattr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr /* in: size bytes */, size_t size);
MockActualCall& syscall_mount_setattr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr, size_t size) {
    return mock().actualCall("mount_setattr")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_move_mount
// int move_mount(int from_dirfd, const char *from_path, int to_dirfd, const char *to_path, unsigned int flags);
MockActualCall& syscall_move_mount(int from_dirfd, const char *from_path, int to_dirfd, const char *to_path, unsigned int flags) {
    return mock().actualCall("move_mount")
        .withParameter("from_dirfd", plain(from_dirfd))
        .withParameter("from_path", from_path)
        .withParameter("to_dirfd", plain(to_dirfd))
        .withParameter("to_path", to_path)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_move_pages
// long move_pages(int pid, unsigned long count, void *pages[count] /* in */, const int nodes[count], int status[count], int flags);
MockActualCall& syscall_move_pages(int pid, unsigned long count, void **pages, const int *nodes, int *status, int flags) {
    return mock().actualCall("move_pages")
        .withParameter("pid", plain(pid))
        .withParameter("count", plain(count))
        .withParameter("pages", bytes(pages), pages == nullptr ? 0 : count * sizeof(*pages))
        .withParameter("nodes", bytes(nodes), nodes == nullptr ? 0 : count * sizeof(*nodes))
        .withOutputParameter("status", output(status))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_mq_getsetattr
// int mq_getsetattr(mqd_t mqdes, const struct mq_attr *newattr, struct mq_attr *oldattr);
MockActualCall& syscall_mq_getsetattr(mqd_t mqdes, const struct mq_attr *newattr, struct mq_attr *oldattr) {
    return mock().actualCall("mq_getsetattr")
        .withParameter("mqdes", plain(mqdes))
        .withParameter("newattr", bytes(newattr), newattr == nullptr ? 0 : size_of(newattr))
        .withOutputParameter("oldattr", output(oldattr));
}
#endif

#ifdef SYS_mq_open
// mqd_t mq_open(const char *name, int oflag, mode_t mode, const struct mq_attr *attr);
MockActualCall& syscall_mq_open(const char *name, int oflag, mode_t mode, const struct mq_attr *attr) {
    return mock().actualCall("mq_open")
        .withParameter("name", name)
        .withParameter("oflag", plain(oflag))
        .withParameter("mode", plain(mode))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size_of(attr));
}
#endif

#ifdef SYS_mremap
// void *mremap(void *old_address, size_t old_size, size_t new_size, int flags, void *new_address);
MockActualCall& syscall_mremap(void *old_address, size_t old_size, size_t new_size, int flags, void *new_address) {
    return mock().actualCall("mremap")
        .withParameter("old_address", address(old_address))
        .withParameter("old_size", plain(old_size))
        .withParameter("new_size", plain(new_size))
        .withParameter("flags", plain(flags))
        .withParameter("new_address", address(new_address));
}
#endif

#ifdef SYS_mseal
// int mseal(void *start, size_t len, unsigned long flags);
MockActualCall& syscall_mseal(void *start, size_t len, unsigned long flags) {
    return mock().actualCall("mseal")
        .withParameter("start", address(start))
        .withParameter("len", plain(len))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_newfstatat
// int newfstatat(int dfd, const char *filename, struct stat *statbuf, int flag);
MockActualCall& syscall_newfstatat(int dfd, const char *filename, struct stat *statbuf, int flag) {
    return mock().actualCall("newfstatat")
        .withParameter("dfd", plain(dfd))
        .withParameter("filename", filename)
        .withOutputParameter("statbuf", output(statbuf))
        .withParameter("flag", plain(flag));
}
#endif

#ifdef SYS_open
// int open(const char *path, int flags, mode_t mode);
MockActualCall& syscall_open(const char *path, int flags, mode_t mode) {
    return mock().actualCall("open")
        .withParameter("path", path)
        .withParameter("flags", plain(flags))
        .withParameter("mode", plain(mode));
}
#endif

#ifdef SYS_open_tree
// int open_tree(int dirfd, const char *path, unsigned int flags);
MockActualCall& syscall_open_tree(int dirfd, const char *path, unsigned int flags) {
    return mock().actualCall("open_tree")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_open_tree_attr
// int open_tree_attr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr /* in: size bytes */, size_t size);
MockActualCall& syscall_open_tree_attr(int dirfd, const char *path, unsigned int flags, struct mount_attr *attr, size_t size) {
    return mock().actualCall("open_tree_attr")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_openat
// int openat(int dirfd, const char *path, int flags, mode_t mode);
MockActualCall& syscall_openat(int dirfd, const char *path, int flags, mode_t mode) {
    return mock().actualCall("openat")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("flags", plain(flags))
        .withParameter("mode", plain(mode));
}
#endif

#ifdef SYS_openat2
// long openat2(int dirfd, const char *path, struct open_how *how /* in: size bytes */, size_t size);
MockActualCall& syscall_openat2(int dirfd, const char *path, struct open_how *how, size_t size) {
    return mock().actualCall("openat2")
        .withParameter("dirfd", plain(dirfd))
        .withParameter("path", path)
        .withParameter("how", bytes(how), how == nullptr ? 0 : size)
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_perf_event_open
// int perf_event_open(struct perf_event_attr *attr /* in */, pid_t pid, int cpu, int group_fd, unsigned long flags);
MockActualCall& syscall_perf_event_open(struct perf_event_attr *attr, pid_t pid, int cpu, int group_fd, unsigned long flags) {
    return mock().actualCall("perf_event_open")
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size_of(attr))
        .withParameter("pid", plain(pid))
        .withParameter("cpu", plain(cpu))
        .withParameter("group_fd", plain(group_fd))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_pidfd_getfd
// int pidfd_getfd(int pidfd, int targetfd, unsigned int flags);
MockActualCall& syscall_pidfd_getfd(int pidfd, int targetfd, unsigned int flags) {
    return mock().actualCall("pidfd_getfd")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("targetfd", plain(targetfd))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_pidfd_open
// int pidfd_open(pid_t pid, unsigned int flags);
MockActualCall& syscall_pidfd_open(pid_t pid, unsigned int flags) {
    return mock().actualCall("pidfd_open")
        .withParameter("pid", plain(pid))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_pidfd_send_signal
// int pidfd_send_signal(int pidfd, int sig, siginfo_t *info /* in */, unsigned int flags);
MockActualCall& syscall_pidfd_send_signal(int pidfd, int sig, siginfo_t *info, unsigned int flags) {
    return mock().actualCall("pidfd_send_signal")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("sig", plain(sig))
        .withParameter("info", bytes(info), info == nullptr ? 0 : size_of(info))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_pivot_root
// int pivot_root(const char *new_root, const char *put_old);
MockActualCall& syscall_pivot_root(const char *new_root, const char *put_old) {
    return mock().actualCall("pivot_root")
        .withParameter("new_root", new_root)
        .withParameter("put_old", put_old);
}
#endif

#ifdef SYS_prctl
// int prctl(int op, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5);
MockActualCall& syscall_prctl(int op, unsigned long arg2, unsigned long arg3, unsigned long arg4, unsigned long arg5) {
    return mock().actualCall("prctl")
        .withParameter("op", plain(op))
        .withParameter("arg2", plain(arg2))
        .withParameter("arg3", plain(arg3))
        .withParameter("arg4", plain(arg4))
        .withParameter("arg5", plain(arg5));
}
#endif

#ifdef SYS_pread64
// ssize_t pread64(int fd, void buf[count], size_t count, off_t pos);
MockActualCall& syscall_pread64(int fd, void *buf, size_t count, off_t pos) {
    return mock().actualCall("pread64")
        .withParameter("fd", plain(fd))
        .withOutputParameter("buf", output(buf))
        .withParameter("count", plain(count))
        .withParameter("pos", plain(pos));
}
#endif

#ifdef SYS_prlimit64
// int prlimit64(pid_t pid, unsigned int resource, const struct rlimit *new_rlim, struct rlimit *old_rlim);
MockActualCall& syscall_prlimit64(pid_t pid, unsigned int resource, const struct rlimit *new_rlim, struct rlimit *old_rlim) {
    return mock().actualCall("prlimit64")
        .withParameter("pid", plain(pid))
        .withParameter("resource", plain(resource))
        .withParameter("new_rlim", bytes(new_rlim), new_rlim == nullptr ? 0 : size_of(new_rlim))
        .withOutputParameter("old_rlim", output(old_rlim));
}
#endif

#ifdef SYS_process_madvise
// ssize_t process_madvise(int pidfd, const struct iovec iovec[n], size_t n, int advice, unsigned int flags);
MockActualCall& syscall_process_madvise(int pidfd, const struct iovec *iovec, size_t n, int advice, unsigned int flags) {
    return mock().actualCall("process_madvise")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("iovec", bytes(iovec), iovec == nullptr ? 0 : n * sizeof(*iovec))
        .withParameter("n", plain(n))
        .withParameter("advice", plain(advice))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_process_mrelease
// int process_mrelease(int pidfd, unsigned int flags);
MockActualCall& syscall_process_mrelease(int pidfd, unsigned int flags) {
    return mock().actualCall("process_mrelease")
        .withParameter("pidfd", plain(pidfd))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_pselect6
// int pselect6(int n, fd_set *inp /* in, out */, fd_set *outp /* in, out */, fd_set *exp /* in, out */, struct timespec *tsp /* in, out */, void *sig);
MockActualCall& syscall_pselect6(int n, fd_set *inp, fd_set *outp, fd_set *exp, struct timespec *tsp, void *sig) {
    return mock().actualCall("pselect6")
        .withParameter("n", plain(n))
        .withParameter("inp", bytes(inp), inp == nullptr ? 0 : size_of(inp))
        .withOutputParameter("inp", output(inp))
        .withParameter("outp", bytes(outp), outp == nullptr ? 0 : size_of(outp))
        .withOutputParameter("outp", output(outp))
        .withParameter("exp", bytes(exp), exp == nullptr ? 0 : size_of(exp))
        .withOutputParameter("exp", output(exp))
        .withParameter("tsp", bytes(tsp), tsp == nullptr ? 0 : size_of(tsp))
        .withOutputParameter("tsp", output(tsp))
        .withParameter("sig", address(sig));
}
#endif

#ifdef SYS_ptrace
// long ptrace(long op, pid_t pid, void *addr, void *data);
MockActualCall& syscall_ptrace(long op, pid_t pid, void *addr, void *data) {
    return mock().actualCall("ptrace")
        .withParameter("op", plain(op))
        .withParameter("pid", plain(pid))
        .withParameter("addr", address(addr))
        .withParameter("data", address(data));
}
#endif

#ifdef SYS_pwrite64
// ssize_t pwrite64(int fd, const void buf[count], size_t count, off_t pos);
MockActualCall& syscall_pwrite64(int fd, const void *buf, size_t count, off_t pos) {
    return mock().actualCall("pwrite64")
        .withParameter("fd", plain(fd))
        .withParameter("buf", bytes(buf), buf == nullptr ? 0 : count)
        .withParameter("count", plain(count))
        .withParameter("pos", plain(pos));
}
#endif

#ifdef SYS_quotactl_fd
// int quotactl_fd(int fd, int op, int id, caddr_t addr /* address */);
MockActualCall& syscall_quotactl_fd(int fd, int op, int id, caddr_t addr) {
    return mock().actualCall("quotactl_fd")
        .withParameter("fd", plain(fd))
        .withParameter("op", plain(op))
        .withParameter("id", plain(id))
        .withParameter("addr", address(addr));
}
#endif

#ifdef SYS_reboot
// int reboot(int magic, int magic2, int op, void *arg);
MockActualCall& syscall_reboot(int magic, int magic2, int op, void *arg) {
    return mock().actualCall("reboot")
        .withParameter("magic", plain(magic))
        .withParameter("magic2", plain(magic2))
        .withParameter("op", plain(op))
        .withParameter("arg", address(arg));
}
#endif

#ifdef SYS_removexattrat
// int removexattrat(int dfd, const char *pathname, unsigned int at_flags, const char *name);
MockActualCall& syscall_removexattrat(int dfd, const char *pathname, unsigned int at_flags, const char *name) {
    return mock().actualCall("removexattrat")
        .withParameter("dfd", plain(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", plain(at_flags))
        .withParameter("name", name);
}
#endif

#ifdef SYS_request_key
// key_serial_t request_key(const char *type, const char *description, const char *callout_info, key_serial_t dest_keyring);
MockActualCall& syscall_request_key(const char *type, const char *description, const char *callout_info, key_serial_t dest_keyring) {
    return mock().actualCall("request_key")
        .withParameter("type", type)
        .withParameter("description", description)
        .withParameter("callout_info", callout_info)
        .withParameter("dest_keyring", plain(dest_keyring));
}
#endif

#ifdef SYS_restart_syscall
// long restart_syscall(void);
MockActualCall& syscall_restart_syscall() {
    return mock().actualCall("restart_syscall");
}
#endif

#ifdef SYS_rseq
// int rseq(struct rseq *rseq /* address */, uint32_t rseq_len, int flags, uint32_t sig);
MockActualCall& syscall_rseq(struct rseq *rseq, uint32_t rseq_len, int flags, uint32_t sig) {
    return mock().actualCall("rseq")
        .withParameter("rseq", address(rseq))
        .withParameter("rseq_len", plain(rseq_len))
        .withParameter("flags", plain(flags))
        .withParameter("sig", plain(sig));
}
#endif

#ifdef SYS_rt_sigaction
// int rt_sigaction(int sig, const struct sigaction *act, struct sigaction *oact, size_t sigsetsize);
MockActualCall& syscall_rt_sigaction(int sig, const struct sigaction *act, struct sigaction *oact, size_t sigsetsize) {
    return mock().actualCall("rt_sigaction")
        .withParameter("sig", plain(sig))
        .withParameter("act", bytes(act), act == nullptr ? 0 : size_of(act))
        .withOutputParameter("oact", output(oact))
        .withParameter("sigsetsize", plain(sigsetsize));
}
#endif

#ifdef SYS_rt_sigpending
// int rt_sigpending(sigset_t *uset, size_t sigsetsize);
MockActualCall& syscall_rt_sigpending(sigset_t *uset, size_t sigsetsize) {
    return mock().actualCall("rt_sigpending")
        .withOutputParameter("uset", output(uset))
        .withParameter("sigsetsize", plain(sigsetsize));
}
#endif

#ifdef SYS_rt_sigprocmask
// int rt_sigprocmask(int how, const sigset_t *set, sigset_t *oldset, size_t sigsetsize);
MockActualCall& syscall_rt_sigprocmask(int how, const sigset_t *set, sigset_t *oldset, size_t sigsetsize) {
    return mock().actualCall("rt_sigprocmask")
        .withParameter("how", plain(how))
        .withParameter("set", bytes(set), set == nullptr ? 0 : size_of(set))
        .withOutputParameter("oldset", output(oldset))
        .withParameter("sigsetsize", plain(sigsetsize));
}
#endif

#ifdef SYS_rt_sigqueueinfo
// int rt_sigqueueinfo(pid_t tgid, int sig, siginfo_t *info /* in */);
MockActualCall& syscall_rt_sigqueueinfo(pid_t tgid, int sig, siginfo_t *info) {
    return mock().actualCall("rt_sigqueueinfo")
        .withParameter("tgid", plain(tgid))
        .withParameter("sig", plain(sig))
        .withParameter("info", bytes(info), info == nullptr ? 0 : size_of(info));
}
#endif

#ifdef SYS_rt_sigsuspend
// int rt_sigsuspend(const sigset_t *unewset, size_t sigsetsize);
MockActualCall& syscall_rt_sigsuspend(const sigset_t *unewset, size_t sigsetsize) {
    return mock().actualCall("rt_sigsuspend")
        .withParameter("unewset", bytes(unewset), unewset == nullptr ? 0 : size_of(unewset))
        .withParameter("sigsetsize", plain(sigsetsize));
}
#endif

#ifdef SYS_rt_sigtimedwait
// int rt_sigtimedwait(const sigset_t *uthese, siginfo_t *uinfo, const struct timespec *uts, size_t sigsetsize);
MockActualCall& syscall_rt_sigtimedwait(const sigset_t *uthese, siginfo_t *uinfo, const struct timespec *uts, size_t sigsetsize) {
    return mock().actualCall("rt_sigtimedwait")
        .withParameter("uthese", bytes(uthese), uthese == nullptr ? 0 : size_of(uthese))
        .withOutputParameter("uinfo", output(uinfo))
        .withParameter("uts", bytes(uts), uts == nullptr ? 0 : size_of(uts))
        .withParameter("sigsetsize", plain(sigsetsize));
}
#endif

#ifdef SYS_rt_tgsigqueueinfo
// int rt_tgsigqueueinfo(pid_t tgid, pid_t tid, int sig, siginfo_t *info /* in */);
MockActualCall& syscall_rt_tgsigqueueinfo(pid_t tgid, pid_t tid, int sig, siginfo_t *info) {
    return mock().actualCall("rt_tgsigqueueinfo")
        .withParameter("tgid", plain(tgid))
        .withParameter("tid", plain(tid))
        .withParameter("sig", plain(sig))
        .withParameter("info", bytes(info), info == nullptr ? 0 : size_of(info));
}
#endif

#ifdef SYS_sched_getattr
// int sched_getattr(pid_t pid, struct sched_attr *attr, unsigned int size, unsigned int flags);
MockActualCall& syscall_sched_getattr(pid_t pid, struct sched_attr *attr, unsigned int size, unsigned int flags) {
    return mock().actualCall("sched_getattr")
        .withParameter("pid", plain(pid))
        .withOutputParameter("attr", output(attr))
        .withParameter("size", plain(size))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_sched_setattr
// int sched_setattr(pid_t pid, struct sched_attr *attr /* in: size_in(attr) bytes */, unsigned int flags);
MockActualCall& syscall_sched_setattr(pid_t pid, struct sched_attr *attr, unsigned int flags) {
    return mock().actualCall("sched_setattr")
        .withParameter("pid", plain(pid))
        .withParameter("attr", bytes(attr), attr == nullptr ? 0 : size_in(attr))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_seccomp
// int seccomp(unsigned int operation, unsigned int flags, void *args);
MockActualCall& syscall_seccomp(unsigned int operation, unsigned int flags, void *args) {
    return mock().actualCall("seccomp")
        .withParameter("operation", plain(operation))
        .withParameter("flags", plain(flags))
        .withParameter("args", address(args));
}
#endif

#ifdef SYS_semctl
// int semctl(int semid, int semnum, int op, unsigned long arg);
MockActualCall& syscall_semctl(int semid, int semnum, int op, unsigned long arg) {
    return mock().actualCall("semctl")
        .withParameter("semid", plain(semid))
        .withParameter("semnum", plain(semnum))
        .withParameter("op", plain(op))
        .withParameter("arg", plain(arg));
}
#endif

#ifdef SYS_set_mempolicy
// long set_mempolicy(int mode, const unsigned long nodemask[longs(maxnode)], unsigned long maxnode);
MockActualCall& syscall_set_mempolicy(int mode, const unsigned long *nodemask, unsigned long maxnode) {
    return mock().actualCall("set_mempolicy")
        .withParameter("mode", plain(mode))
        .withParameter("nodemask", bytes(nodemask), nodemask == nullptr ? 0 : longs(maxnode) * sizeof(*nodemask))
        .withParameter("maxnode", plain(maxnode));
}
#endif

#ifdef SYS_set_mempolicy_home_node
// int set_mempolicy_home_node(unsigned long start, unsigned long len, unsigned long home_node, unsigned long flags);
MockActualCall& syscall_set_mempolicy_home_node(unsigned long start, unsigned long len, unsigned long home_node, unsigned long flags) {
    return mock().actualCall("set_mempolicy_home_node")
        .withParameter("start", plain(start))
        .withParameter("len", plain(len))
        .withParameter("home_node", plain(home_node))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_set_robust_list
// long set_robust_list(struct robust_list_head *head /* address */, size_t size);
MockActualCall& syscall_set_robust_list(struct robust_list_head *head, size_t size) {
    return mock().actualCall("set_robust_list")
        .withParameter("head", address(head))
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_set_thread_area
// int set_thread_area(struct user_desc *u_info /* address */);
MockActualCall& syscall_set_thread_area(struct user_desc *u_info) {
    return mock().actualCall("set_thread_area")
        .withParameter("u_info", address(u_info));
}
#endif

#ifdef SYS_set_tid_address
// pid_t set_tid_address(int *tidptr /* address */);
MockActualCall& syscall_set_tid_address(int *tidptr) {
    return mock().actualCall("set_tid_address")
        .withParameter("tidptr", address(tidptr));
}
#endif

#ifdef SYS_setxattrat
// int setxattrat(int dfd, const char *pathname, unsigned int at_flags, const char *name, const struct xattr_args *uargs /* in: usize bytes */, size_t usize);
MockActualCall& syscall_setxattrat(int dfd, const char *pathname, unsigned int at_flags, const char *name, const struct xattr_args *uargs, size_t usize) {
    return mock().actualCall("setxattrat")
        .withParameter("dfd", plain(dfd))
        .withParameter("pathname", pathname)
        .withParameter("at_flags", plain(at_flags))
        .withParameter("name", name)
        .withParameter("uargs", bytes(uargs), uargs == nullptr ? 0 : usize)
        .withParameter("usize", plain(usize));
}
#endif

#ifdef SYS_signalfd
// int signalfd(int ufd, const sigset_t *user_mask, size_t sizemask);
MockActualCall& syscall_signalfd(int ufd, const sigset_t *user_mask, size_t sizemask) {
    return mock().actualCall("signalfd")
        .withParameter("ufd", plain(ufd))
        .withParameter("user_mask", bytes(user_mask), user_mask == nullptr ? 0 : size_of(user_mask))
        .withParameter("sizemask", plain(sizemask));
}
#endif

#ifdef SYS_signalfd4
// int signalfd4(int ufd, const sigset_t *user_mask, size_t sizemask, int flags);
MockActualCall& syscall_signalfd4(int ufd, const sigset_t *user_mask, size_t sizemask, int flags) {
    return mock().actualCall("signalfd4")
        .withParameter("ufd", plain(ufd))
        .withParameter("user_mask", bytes(user_mask), user_mask == nullptr ? 0 : size_of(user_mask))
        .withParameter("sizemask", plain(sizemask))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_stat
// int stat(const char *path, struct stat *statbuf);
MockActualCall& syscall_stat(const char *path, struct stat *statbuf) {
    return mock().actualCall("stat")
        .withParameter("path", path)
        .withOutputParameter("statbuf", output(statbuf));
}
#endif

#ifdef SYS_statmount
// int statmount(struct mnt_id_req *req /* in: size_in(req) bytes */, struct statmount *smbuf, size_t bufsize, unsigned long flags);
MockActualCall& syscall_statmount(struct mnt_id_req *req, struct statmount *smbuf, size_t bufsize, unsigned long flags) {
    return mock().actualCall("statmount")
        .withParameter("req", bytes(req), req == nullptr ? 0 : size_in(req))
        .withOutputParameter("smbuf", output(smbuf))
        .withParameter("bufsize", plain(bufsize))
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_sysfs
// int sysfs(int option);
MockActualCall& syscall_sysfs(int option) {
    return mock().actualCall("sysfs")
        .withParameter("option", plain(option));
}
#endif

#ifdef SYS_syslog
// int syslog(int type, char *bufp, int size);
MockActualCall& syscall_syslog(int type, char *bufp, int size) {
    return mock().actualCall("syslog")
        .withParameter("type", plain(type))
        .withOutputParameter("bufp", output(bufp))
        .withParameter("size", plain(size));
}
#endif

#ifdef SYS_tgkill
// int tgkill(pid_t tgid, pid_t tid, int sig);
MockActualCall& syscall_tgkill(pid_t tgid, pid_t tid, int sig) {
    return mock().actualCall("tgkill")
        .withParameter("tgid", plain(tgid))
        .withParameter("tid", plain(tid))
        .withParameter("sig", plain(sig));
}
#endif

#ifdef SYS_tkill
// int tkill(pid_t tid, int sig);
MockActualCall& syscall_tkill(pid_t tid, int sig) {
    return mock().actualCall("tkill")
        .withParameter("tid", plain(tid))
        .withParameter("sig", plain(sig));
}
#endif

#ifdef SYS_uselib
// int uselib(const char *library);
MockActualCall& syscall_uselib(const char *library) {
    return mock().actualCall("uselib")
        .withParameter("library", library);
}
#endif

#ifdef SYS_userfaultfd
// int userfaultfd(int flags);
MockActualCall& syscall_userfaultfd(int flags) {
    return mock().actualCall("userfaultfd")
        .withParameter("flags", plain(flags));
}
#endif

#ifdef SYS_ustat
// int ustat(dev_t dev, struct ustat *ubuf);
MockActualCall& syscall_ustat(dev_t dev, struct ustat *ubuf) {
    return mock().actualCall("ustat")
        .withParameter("dev", plain(dev))
        .withOutputParameter("ubuf", output(ubuf));
}
#endif

constexpr Numbered numbered[] = {
#ifdef SYS_accept
    {SYS_accept, "accept", [](const Arguments& a) -> long { return answer<long>(call_accept(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_accept4
    {SYS_accept4, "accept4", [](const Arguments& a) -> long { return answer<long>(call_accept4(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_access
    {SYS_access, "access", [](const Arguments& a) -> long { return answer<long>(call_access(a[0], a[1])); }},
#endif
#ifdef SYS_acct
    {SYS_acct, "acct", [](const Arguments& a) -> long { return answer<long>(call_acct(a[0])); }},
#endif
#ifdef SYS_add_key
    {SYS_add_key, "add_key", [](const Arguments& a) -> long { return answer<long>(syscall_add_key(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_adjtimex
    {SYS_adjtimex, "adjtimex", [](const Arguments& a) -> long { return answer<long>(call_adjtimex(a[0])); }},
#endif
#ifdef SYS_alarm
    {SYS_alarm, "alarm", [](const Arguments& a) -> long { return answer<long>(call_alarm(a[0])); }},
#endif
#ifdef SYS_arch_prctl
    {SYS_arch_prctl, "arch_prctl", [](const Arguments& a) -> long { return answer<long>(syscall_arch_prctl(a[0], a[1])); }},
#endif
#ifdef SYS_bind
    {SYS_bind, "bind", [](const Arguments& a) -> long { return answer<long>(call_bind(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_bpf
    {SYS_bpf, "bpf", [](const Arguments& a) -> long { return answer<long>(syscall_bpf(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_brk
    {SYS_brk, "brk", [](const Arguments& a) -> long { return answer<long>(call_brk(a[0])); }},
#endif
#ifdef SYS_cachestat
    {SYS_cachestat, "cachestat", [](const Arguments& a) -> long { return answer<long>(syscall_cachestat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_capget
    {SYS_capget, "capget", [](const Arguments& a) -> long { return answer<long>(syscall_capget(a[0], a[1])); }},
#endif
#ifdef SYS_capset
    {SYS_capset, "capset", [](const Arguments& a) -> long { return answer<long>(syscall_capset(a[0], a[1])); }},
#endif
#ifdef SYS_chdir
    {SYS_chdir, "chdir", [](const Arguments& a) -> long { return answer<long>(call_chdir(a[0])); }},
#endif
#ifdef SYS_chmod
    {SYS_chmod, "chmod", [](const Arguments& a) -> long { return answer<long>(call_chmod(a[0], a[1])); }},
#endif
#ifdef SYS_chown
    {SYS_chown, "chown", [](const Arguments& a) -> long { return answer<long>(call_chown(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_chroot
    {SYS_chroot, "chroot", [](const Arguments& a) -> long { return answer<long>(call_chroot(a[0])); }},
#endif
#ifdef SYS_clock_adjtime
    {SYS_clock_adjtime, "clock_adjtime", [](const Arguments& a) -> long { return answer<long>(call_clock_adjtime(a[0], a[1])); }},
#endif
#ifdef SYS_clock_getres
    {SYS_clock_getres, "clock_getres", [](const Arguments& a) -> long { return answer<long>(call_clock_getres(a[0], a[1])); }},
#endif
#ifdef SYS_clock_gettime
    {SYS_clock_gettime, "clock_gettime", [](const Arguments& a) -> long { return answer<long>(call_clock_gettime(a[0], a[1])); }},
#endif
#ifdef SYS_clock_nanosleep
    {SYS_clock_nanosleep, "clock_nanosleep", [](const Arguments& a) -> long { return answer<long>(call_clock_nanosleep(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_clock_settime
    {SYS_clock_settime, "clock_settime", [](const Arguments& a) -> long { return answer<long>(call_clock_settime(a[0], a[1])); }},
#endif
#ifdef SYS_clone
    {SYS_clone, "clone", [](const Arguments& a) -> long { return answer<long>(syscall_clone(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_clone3
    {SYS_clone3, "clone3", [](const Arguments& a) -> long { return answer<long>(syscall_clone3(a[0], a[1])); }},
#endif
#ifdef SYS_close
    {SYS_close, "close", [](const Arguments& a) -> long { return answer<long>(call_close(a[0])); }},
#endif
#ifdef SYS_close_range
    {SYS_close_range, "close_range", [](const Arguments& a) -> long { return answer<long>(syscall_close_range(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_connect
    {SYS_connect, "connect", [](const Arguments& a) -> long { return answer<long>(call_connect(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_copy_file_range
    {SYS_copy_file_range, "copy_file_range", [](const Arguments& a) -> long { return answer<long>(call_copy_file_range(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_creat
    {SYS_creat, "creat", [](const Arguments& a) -> long { return answer<long>(call_creat(a[0], a[1])); }},
#endif
#ifdef SYS_delete_module
    {SYS_delete_module, "delete_module", [](const Arguments& a) -> long { return answer<long>(syscall_delete_module(a[0], a[1])); }},
#endif
#ifdef SYS_dup
    {SYS_dup, "dup", [](const Arguments& a) -> long { return answer<long>(call_dup(a[0])); }},
#endif
#ifdef SYS_dup2
    {SYS_dup2, "dup2", [](const Arguments& a) -> long { return answer<long>(call_dup2(a[0], a[1])); }},
#endif
#ifdef SYS_dup3
    {SYS_dup3, "dup3", [](const Arguments& a) -> long { return answer<long>(call_dup3(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_epoll_create
    {SYS_epoll_create, "epoll_create", [](const Arguments& a) -> long { return answer<long>(call_epoll_create(a[0])); }},
#endif
#ifdef SYS_epoll_create1
    {SYS_epoll_create1, "epoll_create1", [](const Arguments& a) -> long { return answer<long>(call_epoll_create1(a[0])); }},
#endif
#ifdef SYS_epoll_ctl
    {SYS_epoll_ctl, "epoll_ctl", [](const Arguments& a) -> long { return answer<long>(call_epoll_ctl(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_epoll_pwait
    {SYS_epoll_pwait, "epoll_pwait", [](const Arguments& a) -> long { return answer<long>(call_epoll_pwait(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_epoll_pwait2
    {SYS_epoll_pwait2, "epoll_pwait2", [](const Arguments& a) -> long { return answer<long>(syscall_epoll_pwait2(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_epoll_wait
    {SYS_epoll_wait, "epoll_wait", [](const Arguments& a) -> long { return answer<long>(call_epoll_wait(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_eventfd
    {SYS_eventfd, "eventfd", [](const Arguments& a) -> long { return answer<long>(syscall_eventfd(a[0])); }},
#endif
#ifdef SYS_eventfd2
    {SYS_eventfd2, "eventfd2", [](const Arguments& a) -> long { return answer<long>(syscall_eventfd2(a[0], a[1])); }},
#endif
#ifdef SYS_execve
    {SYS_execve, "execve", [](const Arguments& a) -> long { return answer<long>(call_execve(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_execveat
    {SYS_execveat, "execveat", [](const Arguments& a) -> long { return answer<long>(syscall_execveat(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_exit
    {SYS_exit, "exit", [](const Arguments& a) -> long { return end_test(syscall_exit(a[0])); }},
#endif
#ifdef SYS_exit_group
    {SYS_exit_group, "exit_group", [](const Arguments& a) -> long { return end_test(syscall_exit_group(a[0])); }},
#endif
#ifdef SYS_faccessat
    {SYS_faccessat, "faccessat", [](const Arguments& a) -> long { return answer<long>(call_faccessat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_faccessat2
    {SYS_faccessat2, "faccessat2", [](const Arguments& a) -> long { return answer<long>(syscall_faccessat2(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_fadvise64
    {SYS_fadvise64, "fadvise64", [](const Arguments& a) -> long { return answer<long>(syscall_fadvise64(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_fallocate
    {SYS_fallocate, "fallocate", [](const Arguments& a) -> long { return answer<long>(call_fallocate(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_fanotify_init
    {SYS_fanotify_init, "fanotify_init", [](const Arguments& a) -> long { return answer<long>(call_fanotify_init(a[0], a[1])); }},
#endif
#ifdef SYS_fanotify_mark
    {SYS_fanotify_mark, "fanotify_mark", [](const Arguments& a) -> long { return answer<long>(call_fanotify_mark(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_fchdir
    {SYS_fchdir, "fchdir", [](const Arguments& a) -> long { return answer<long>(call_fchdir(a[0])); }},
#endif
#ifdef SYS_fchmod
    {SYS_fchmod, "fchmod", [](const Arguments& a) -> long { return answer<long>(call_fchmod(a[0], a[1])); }},
#endif
#ifdef SYS_fchmodat
    {SYS_fchmodat, "fchmodat", [](const Arguments& a) -> long { return answer<long>(call_fchmodat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_fchmodat2
    {SYS_fchmodat2, "fchmodat2", [](const Arguments& a) -> long { return answer<long>(syscall_fchmodat2(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_fchown
    {SYS_fchown, "fchown", [](const Arguments& a) -> long { return answer<long>(call_fchown(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_fchownat
    {SYS_fchownat, "fchownat", [](const Arguments& a) -> long { return answer<long>(call_fchownat(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_fcntl
    {SYS_fcntl, "fcntl", [](const Arguments& a) -> long { return answer<long>(syscall_fcntl(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_fdatasync
    {SYS_fdatasync, "fdatasync", [](const Arguments& a) -> long { return answer<long>(call_fdatasync(a[0])); }},
#endif
#ifdef SYS_fgetxattr
    {SYS_fgetxattr, "fgetxattr", [](const Arguments& a) -> long { return answer<long>(call_fgetxattr(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_file_getattr
    {SYS_file_getattr, "file_getattr", [](const Arguments& a) -> long { return answer<long>(syscall_file_getattr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_file_setattr
    {SYS_file_setattr, "file_setattr", [](const Arguments& a) -> long { return answer<long>(syscall_file_setattr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_finit_module
    {SYS_finit_module, "finit_module", [](const Arguments& a) -> long { return answer<long>(syscall_finit_module(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_flistxattr
    {SYS_flistxattr, "flistxattr", [](const Arguments& a) -> long { return answer<long>(call_flistxattr(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_flock
    {SYS_flock, "flock", [](const Arguments& a) -> long { return answer<long>(call_flock(a[0], a[1])); }},
#endif
#ifdef SYS_fork
    {SYS_fork, "fork", [](const Arguments&) -> long { return answer<long>(call_fork()); }},
#endif
#ifdef SYS_fremovexattr
    {SYS_fremovexattr, "fremovexattr", [](const Arguments& a) -> long { return answer<long>(call_fremovexattr(a[0], a[1])); }},
#endif
#ifdef SYS_fsconfig
    {SYS_fsconfig, "fsconfig", [](const Arguments& a) -> long { return answer<long>(syscall_fsconfig(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_fsetxattr
    {SYS_fsetxattr, "fsetxattr", [](const Arguments& a) -> long { return answer<long>(call_fsetxattr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_fsmount
    {SYS_fsmount, "fsmount", [](const Arguments& a) -> long { return answer<long>(syscall_fsmount(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_fsopen
    {SYS_fsopen, "fsopen", [](const Arguments& a) -> long { return answer<long>(syscall_fsopen(a[0], a[1])); }},
#endif
#ifdef SYS_fspick
    {SYS_fspick, "fspick", [](const Arguments& a) -> long { return answer<long>(syscall_fspick(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_fstat
    {SYS_fstat, "fstat", [](const Arguments& a) -> long { return answer<long>(syscall_fstat(a[0], a[1])); }},
#endif
#ifdef SYS_fstatfs
    {SYS_fstatfs, "fstatfs", [](const Arguments& a) -> long { return answer<long>(call_fstatfs(a[0], a[1])); }},
#endif
#ifdef SYS_fsync
    {SYS_fsync, "fsync", [](const Arguments& a) -> long { return answer<long>(call_fsync(a[0])); }},
#endif
#ifdef SYS_ftruncate
    {SYS_ftruncate, "ftruncate", [](const Arguments& a) -> long { return answer<long>(call_ftruncate(a[0], a[1])); }},
#endif
#ifdef SYS_futex
    {SYS_futex, "futex", [](const Arguments& a) -> long { return answer<long>(syscall_futex(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_futex_requeue
    {SYS_futex_requeue, "futex_requeue", [](const Arguments& a) -> long { return answer<long>(syscall_futex_requeue(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_futex_wait
    {SYS_futex_wait, "futex_wait", [](const Arguments& a) -> long { return answer<long>(syscall_futex_wait(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_futex_waitv
    {SYS_futex_waitv, "futex_waitv", [](const Arguments& a) -> long { return answer<long>(syscall_futex_waitv(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_futex_wake
    {SYS_futex_wake, "futex_wake", [](const Arguments& a) -> long { return answer<long>(syscall_futex_wake(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_futimesat
    {SYS_futimesat, "futimesat", [](const Arguments& a) -> long { return answer<long>(call_futimesat(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_get_mempolicy
    {SYS_get_mempolicy, "get_mempolicy", [](const Arguments& a) -> long { return answer<long>(syscall_get_mempolicy(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_get_robust_list
    {SYS_get_robust_list, "get_robust_list", [](const Arguments& a) -> long { return answer<long>(syscall_get_robust_list(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_get_thread_area
    {SYS_get_thread_area, "get_thread_area", [](const Arguments&) -> long { return answer<long>(syscall_get_thread_area()); }},
#endif
#ifdef SYS_getcpu
    {SYS_getcpu, "getcpu", [](const Arguments& a) -> long { return answer<long>(call_getcpu(a[0], a[1])); }},
#endif
#ifdef SYS_getcwd
    {SYS_getcwd, "getcwd", [](const Arguments& a) -> long { return answer<long>(call_getcwd(a[0], a[1])); }},
#endif
#ifdef SYS_getdents
    {SYS_getdents, "getdents", [](const Arguments& a) -> long { return answer<long>(syscall_getdents(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getdents64
    {SYS_getdents64, "getdents64", [](const Arguments& a) -> long { return answer<long>(syscall_getdents64(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getegid
    {SYS_getegid, "getegid", [](const Arguments&) -> long { return answer<long>(call_getegid()); }},
#endif
#ifdef SYS_geteuid
    {SYS_geteuid, "geteuid", [](const Arguments&) -> long { return answer<long>(call_geteuid()); }},
#endif
#ifdef SYS_getgid
    {SYS_getgid, "getgid", [](const Arguments&) -> long { return answer<long>(call_getgid()); }},
#endif
#ifdef SYS_getgroups
    {SYS_getgroups, "getgroups", [](const Arguments& a) -> long { return answer<long>(call_getgroups(a[0], a[1])); }},
#endif
#ifdef SYS_getitimer
    {SYS_getitimer, "getitimer", [](const Arguments& a) -> long { return answer<long>(call_getitimer(a[0], a[1])); }},
#endif
#ifdef SYS_getpeername
    {SYS_getpeername, "getpeername", [](const Arguments& a) -> long { return answer<long>(call_getpeername(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getpgid
    {SYS_getpgid, "getpgid", [](const Arguments& a) -> long { return answer<long>(call_getpgid(a[0])); }},
#endif
#ifdef SYS_getpgrp
    {SYS_getpgrp, "getpgrp", [](const Arguments&) -> long { return answer<long>(call_getpgrp()); }},
#endif
#ifdef SYS_getpid
    {SYS_getpid, "getpid", [](const Arguments&) -> long { return answer<long>(call_getpid()); }},
#endif
#ifdef SYS_getppid
    {SYS_getppid, "getppid", [](const Arguments&) -> long { return answer<long>(call_getppid()); }},
#endif
#ifdef SYS_getpriority
    {SYS_getpriority, "getpriority", [](const Arguments& a) -> long { return answer<long>(call_getpriority(a[0], a[1])); }},
#endif
#ifdef SYS_getrandom
    {SYS_getrandom, "getrandom", [](const Arguments& a) -> long { return answer<long>(call_getrandom(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getresgid
    {SYS_getresgid, "getresgid", [](const Arguments& a) -> long { return answer<long>(call_getresgid(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getresuid
    {SYS_getresuid, "getresuid", [](const Arguments& a) -> long { return answer<long>(call_getresuid(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getrlimit
    {SYS_getrlimit, "getrlimit", [](const Arguments& a) -> long { return answer<long>(call_getrlimit(a[0], a[1])); }},
#endif
#ifdef SYS_getrusage
    {SYS_getrusage, "getrusage", [](const Arguments& a) -> long { return answer<long>(call_getrusage(a[0], a[1])); }},
#endif
#ifdef SYS_getsid
    {SYS_getsid, "getsid", [](const Arguments& a) -> long { return answer<long>(call_getsid(a[0])); }},
#endif
#ifdef SYS_getsockname
    {SYS_getsockname, "getsockname", [](const Arguments& a) -> long { return answer<long>(call_getsockname(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_getsockopt
    {SYS_getsockopt, "getsockopt", [](const Arguments& a) -> long { return answer<long>(call_getsockopt(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_gettid
    {SYS_gettid, "gettid", [](const Arguments&) -> long { return answer<long>(syscall_gettid()); }},
#endif
#ifdef SYS_gettimeofday
    {SYS_gettimeofday, "gettimeofday", [](const Arguments& a) -> long { return answer<long>(call_gettimeofday(a[0], a[1])); }},
#endif
#ifdef SYS_getuid
    {SYS_getuid, "getuid", [](const Arguments&) -> long { return answer<long>(call_getuid()); }},
#endif
#ifdef SYS_getxattr
    {SYS_getxattr, "getxattr", [](const Arguments& a) -> long { return answer<long>(call_getxattr(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_getxattrat
    {SYS_getxattrat, "getxattrat", [](const Arguments& a) -> long { return answer<long>(syscall_getxattrat(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_init_module
    {SYS_init_module, "init_module", [](const Arguments& a) -> long { return answer<long>(syscall_init_module(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_inotify_add_watch
    {SYS_inotify_add_watch, "inotify_add_watch", [](const Arguments& a) -> long { return answer<long>(call_inotify_add_watch(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_inotify_init
    {SYS_inotify_init, "inotify_init", [](const Arguments&) -> long { return answer<long>(call_inotify_init()); }},
#endif
#ifdef SYS_inotify_init1
    {SYS_inotify_init1, "inotify_init1", [](const Arguments& a) -> long { return answer<long>(call_inotify_init1(a[0])); }},
#endif
#ifdef SYS_inotify_rm_watch
    {SYS_inotify_rm_watch, "inotify_rm_watch", [](const Arguments& a) -> long { return answer<long>(call_inotify_rm_watch(a[0], a[1])); }},
#endif
#ifdef SYS_io_cancel
    {SYS_io_cancel, "io_cancel", [](const Arguments& a) -> long { return answer<long>(syscall_io_cancel(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_io_destroy
    {SYS_io_destroy, "io_destroy", [](const Arguments& a) -> long { return answer<long>(syscall_io_destroy(a[0])); }},
#endif
#ifdef SYS_io_getevents
    {SYS_io_getevents, "io_getevents", [](const Arguments& a) -> long { return answer<long>(syscall_io_getevents(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_io_pgetevents
    {SYS_io_pgetevents, "io_pgetevents", [](const Arguments& a) -> long { return answer<long>(syscall_io_pgetevents(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_io_setup
    {SYS_io_setup, "io_setup", [](const Arguments& a) -> long { return answer<long>(syscall_io_setup(a[0], a[1])); }},
#endif
#ifdef SYS_io_submit
    {SYS_io_submit, "io_submit", [](const Arguments& a) -> long { return answer<long>(syscall_io_submit(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_io_uring_enter
    {SYS_io_uring_enter, "io_uring_enter", [](const Arguments& a) -> long { return answer<long>(syscall_io_uring_enter(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_io_uring_register
    {SYS_io_uring_register, "io_uring_register", [](const Arguments& a) -> long { return answer<long>(syscall_io_uring_register(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_io_uring_setup
    {SYS_io_uring_setup, "io_uring_setup", [](const Arguments& a) -> long { return answer<long>(syscall_io_uring_setup(a[0], a[1])); }},
#endif
#ifdef SYS_ioctl
    {SYS_ioctl, "ioctl", [](const Arguments& a) -> long { return answer<long>(syscall_ioctl(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_ioperm
    {SYS_ioperm, "ioperm", [](const Arguments& a) -> long { return answer<long>(call_ioperm(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_iopl
    {SYS_iopl, "iopl", [](const Arguments& a) -> long { return answer<long>(call_iopl(a[0])); }},
#endif
#ifdef SYS_ioprio_get
    {SYS_ioprio_get, "ioprio_get", [](const Arguments& a) -> long { return answer<long>(syscall_ioprio_get(a[0], a[1])); }},
#endif
#ifdef SYS_ioprio_set
    {SYS_ioprio_set, "ioprio_set", [](const Arguments& a) -> long { return answer<long>(syscall_ioprio_set(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_kcmp
    {SYS_kcmp, "kcmp", [](const Arguments& a) -> long { return answer<long>(syscall_kcmp(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_kexec_file_load
    {SYS_kexec_file_load, "kexec_file_load", [](const Arguments& a) -> long { return answer<long>(syscall_kexec_file_load(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_kexec_load
    {SYS_kexec_load, "kexec_load", [](const Arguments& a) -> long { return answer<long>(syscall_kexec_load(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_keyctl
    {SYS_keyctl, "keyctl", [](const Arguments& a) -> long { return answer<long>(syscall_keyctl(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_kill
    {SYS_kill, "kill", [](const Arguments& a) -> long { return answer<long>(call_kill(a[0], a[1])); }},
#endif
#ifdef SYS_landlock_add_rule
    {SYS_landlock_add_rule, "landlock_add_rule", [](const Arguments& a) -> long { return answer<long>(syscall_landlock_add_rule(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_landlock_create_ruleset
    {SYS_landlock_create_ruleset, "landlock_create_ruleset", [](const Arguments& a) -> long { return answer<long>(syscall_landlock_create_ruleset(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_landlock_restrict_self
    {SYS_landlock_restrict_self, "landlock_restrict_self", [](const Arguments& a) -> long { return answer<long>(syscall_landlock_restrict_self(a[0], a[1])); }},
#endif
#ifdef SYS_lchown
    {SYS_lchown, "lchown", [](const Arguments& a) -> long { return answer<long>(call_lchown(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_lgetxattr
    {SYS_lgetxattr, "lgetxattr", [](const Arguments& a) -> long { return answer<long>(call_lgetxattr(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_link
    {SYS_link, "link", [](const Arguments& a) -> long { return answer<long>(call_link(a[0], a[1])); }},
#endif
#ifdef SYS_linkat
    {SYS_linkat, "linkat", [](const Arguments& a) -> long { return answer<long>(call_linkat(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_listen
    {SYS_listen, "listen", [](const Arguments& a) -> long { return answer<long>(call_listen(a[0], a[1])); }},
#endif
#ifdef SYS_listmount
    {SYS_listmount, "listmount", [](const Arguments& a) -> long { return answer<long>(syscall_listmount(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_listns
    {SYS_listns, "listns", [](const Arguments& a) -> long { return answer<long>(syscall_listns(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_listxattr
    {SYS_listxattr, "listxattr", [](const Arguments& a) -> long { return answer<long>(call_listxattr(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_listxattrat
    {SYS_listxattrat, "listxattrat", [](const Arguments& a) -> long { return answer<long>(syscall_listxattrat(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_llistxattr
    {SYS_llistxattr, "llistxattr", [](const Arguments& a) -> long { return answer<long>(call_llistxattr(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_lookup_dcookie
    {SYS_lookup_dcookie, "lookup_dcookie", [](const Arguments& a) -> long { return answer<long>(syscall_lookup_dcookie(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_lremovexattr
    {SYS_lremovexattr, "lremovexattr", [](const Arguments& a) -> long { return answer<long>(call_lremovexattr(a[0], a[1])); }},
#endif
#ifdef SYS_lseek
    {SYS_lseek, "lseek", [](const Arguments& a) -> long { return answer<long>(call_lseek(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_lsetxattr
    {SYS_lsetxattr, "lsetxattr", [](const Arguments& a) -> long { return answer<long>(call_lsetxattr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_lsm_get_self_attr
    {SYS_lsm_get_self_attr, "lsm_get_self_attr", [](const Arguments& a) -> long { return answer<long>(syscall_lsm_get_self_attr(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_lsm_list_modules
    {SYS_lsm_list_modules, "lsm_list_modules", [](const Arguments& a) -> long { return answer<long>(syscall_lsm_list_modules(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_lsm_set_self_attr
    {SYS_lsm_set_self_attr, "lsm_set_self_attr", [](const Arguments& a) -> long { return answer<long>(syscall_lsm_set_self_attr(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_lstat
    {SYS_lstat, "lstat", [](const Arguments& a) -> long { return answer<long>(syscall_lstat(a[0], a[1])); }},
#endif
#ifdef SYS_madvise
    {SYS_madvise, "madvise", [](const Arguments& a) -> long { return answer<long>(call_madvise(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_map_shadow_stack
    {SYS_map_shadow_stack, "map_shadow_stack", [](const Arguments& a) -> long { return answer<long>(syscall_map_shadow_stack(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mbind
    {SYS_mbind, "mbind", [](const Arguments& a) -> long { return answer<long>(syscall_mbind(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_membarrier
    {SYS_membarrier, "membarrier", [](const Arguments& a) -> long { return answer<long>(syscall_membarrier(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_memfd_create
    {SYS_memfd_create, "memfd_create", [](const Arguments& a) -> long { return answer<long>(call_memfd_create(a[0], a[1])); }},
#endif
#ifdef SYS_memfd_secret
    {SYS_memfd_secret, "memfd_secret", [](const Arguments& a) -> long { return answer<long>(syscall_memfd_secret(a[0])); }},
#endif
#ifdef SYS_migrate_pages
    {SYS_migrate_pages, "migrate_pages", [](const Arguments& a) -> long { return answer<long>(syscall_migrate_pages(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_mincore
    {SYS_mincore, "mincore", [](const Arguments& a) -> long { return answer<long>(call_mincore(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mkdir
    {SYS_mkdir, "mkdir", [](const Arguments& a) -> long { return answer<long>(call_mkdir(a[0], a[1])); }},
#endif
#ifdef SYS_mkdirat
    {SYS_mkdirat, "mkdirat", [](const Arguments& a) -> long { return answer<long>(call_mkdirat(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mknod
    {SYS_mknod, "mknod", [](const Arguments& a) -> long { return answer<long>(syscall_mknod(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mknodat
    {SYS_mknodat, "mknodat", [](const Arguments& a) -> long { return answer<long>(syscall_mknodat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_mlock
    {SYS_mlock, "mlock", [](const Arguments& a) -> long { return answer<long>(call_mlock(a[0], a[1])); }},
#endif
#ifdef SYS_mlock2
    {SYS_mlock2, "mlock2", [](const Arguments& a) -> long { return answer<long>(call_mlock2(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mlockall
    {SYS_mlockall, "mlockall", [](const Arguments& a) -> long { return answer<long>(call_mlockall(a[0])); }},
#endif
#ifdef SYS_mmap
    {SYS_mmap, "mmap", [](const Arguments& a) -> long { return answer<long>(call_mmap(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_modify_ldt
    {SYS_modify_ldt, "modify_ldt", [](const Arguments& a) -> long { return answer<long>(syscall_modify_ldt(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mount
    {SYS_mount, "mount", [](const Arguments& a) -> long { return answer<long>(call_mount(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_mount_setattr
    {SYS_mount_setattr, "mount_setattr", [](const Arguments& a) -> long { return answer<long>(syscall_mount_setattr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_move_mount
    {SYS_move_mount, "move_mount", [](const Arguments& a) -> long { return answer<long>(syscall_move_mount(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_move_pages
    {SYS_move_pages, "move_pages", [](const Arguments& a) -> long { return answer<long>(syscall_move_pages(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_mprotect
    {SYS_mprotect, "mprotect", [](const Arguments& a) -> long { return answer<long>(call_mprotect(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mq_getsetattr
    {SYS_mq_getsetattr, "mq_getsetattr", [](const Arguments& a) -> long { return answer<long>(syscall_mq_getsetattr(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_mq_notify
    {SYS_mq_notify, "mq_notify", [](const Arguments& a) -> long { return answer<long>(call_mq_notify(a[0], a[1])); }},
#endif
#ifdef SYS_mq_open
    {SYS_mq_open, "mq_open", [](const Arguments& a) -> long { return answer<long>(syscall_mq_open(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_mq_timedreceive
    {SYS_mq_timedreceive, "mq_timedreceive", [](const Arguments& a) -> long { return answer<long>(call_mq_timedreceive(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_mq_timedsend
    {SYS_mq_timedsend, "mq_timedsend", [](const Arguments& a) -> long { return answer<long>(call_mq_timedsend(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_mq_unlink
    {SYS_mq_unlink, "mq_unlink", [](const Arguments& a) -> long { return answer<long>(call_mq_unlink(a[0])); }},
#endif
#ifdef SYS_mremap
    {SYS_mremap, "mremap", [](const Arguments& a) -> long { return answer<long>(syscall_mremap(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_mseal
    {SYS_mseal, "mseal", [](const Arguments& a) -> long { return answer<long>(syscall_mseal(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_msgctl
    {SYS_msgctl, "msgctl", [](const Arguments& a) -> long { return answer<long>(call_msgctl(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_msgget
    {SYS_msgget, "msgget", [](const Arguments& a) -> long { return answer<long>(call_msgget(a[0], a[1])); }},
#endif
#ifdef SYS_msgrcv
    {SYS_msgrcv, "msgrcv", [](const Arguments& a) -> long { return answer<long>(call_msgrcv(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_msgsnd
    {SYS_msgsnd, "msgsnd", [](const Arguments& a) -> long { return answer<long>(call_msgsnd(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_msync
    {SYS_msync, "msync", [](const Arguments& a) -> long { return answer<long>(call_msync(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_munlock
    {SYS_munlock, "munlock", [](const Arguments& a) -> long { return answer<long>(call_munlock(a[0], a[1])); }},
#endif
#ifdef SYS_munlockall
    {SYS_munlockall, "munlockall", [](const Arguments&) -> long { return answer<long>(call_munlockall()); }},
#endif
#ifdef SYS_munmap
    {SYS_munmap, "munmap", [](const Arguments& a) -> long { return answer<long>(call_munmap(a[0], a[1])); }},
#endif
#ifdef SYS_name_to_handle_at
    {SYS_name_to_handle_at, "name_to_handle_at", [](const Arguments& a) -> long { return answer<long>(call_name_to_handle_at(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_nanosleep
    {SYS_nanosleep, "nanosleep", [](const Arguments& a) -> long { return answer<long>(call_nanosleep(a[0], a[1])); }},
#endif
#ifdef SYS_newfstatat
    {SYS_newfstatat, "newfstatat", [](const Arguments& a) -> long { return answer<long>(syscall_newfstatat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_open
    {SYS_open, "open", [](const Arguments& a) -> long { return answer<long>(syscall_open(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_open_by_handle_at
    {SYS_open_by_handle_at, "open_by_handle_at", [](const Arguments& a) -> long { return answer<long>(call_open_by_handle_at(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_open_tree
    {SYS_open_tree, "open_tree", [](const Arguments& a) -> long { return answer<long>(syscall_open_tree(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_open_tree_attr
    {SYS_open_tree_attr, "open_tree_attr", [](const Arguments& a) -> long { return answer<long>(syscall_open_tree_attr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_openat
    {SYS_openat, "openat", [](const Arguments& a) -> long { return answer<long>(syscall_openat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_openat2
    {SYS_openat2, "openat2", [](const Arguments& a) -> long { return answer<long>(syscall_openat2(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_pause
    {SYS_pause, "pause", [](const Arguments&) -> long { return answer<long>(call_pause()); }},
#endif
#ifdef SYS_perf_event_open
    {SYS_perf_event_open, "perf_event_open", [](const Arguments& a) -> long { return answer<long>(syscall_perf_event_open(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_personality
    {SYS_personality, "personality", [](const Arguments& a) -> long { return answer<long>(call_personality(a[0])); }},
#endif
#ifdef SYS_pidfd_getfd
    {SYS_pidfd_getfd, "pidfd_getfd", [](const Arguments& a) -> long { return answer<long>(syscall_pidfd_getfd(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_pidfd_open
    {SYS_pidfd_open, "pidfd_open", [](const Arguments& a) -> long { return answer<long>(syscall_pidfd_open(a[0], a[1])); }},
#endif
#ifdef SYS_pidfd_send_signal
    {SYS_pidfd_send_signal, "pidfd_send_signal", [](const Arguments& a) -> long { return answer<long>(syscall_pidfd_send_signal(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_pipe
    {SYS_pipe, "pipe", [](const Arguments& a) -> long { return answer<long>(call_pipe(a[0])); }},
#endif
#ifdef SYS_pipe2
    {SYS_pipe2, "pipe2", [](const Arguments& a) -> long { return answer<long>(call_pipe2(a[0], a[1])); }},
#endif
#ifdef SYS_pivot_root
    {SYS_pivot_root, "pivot_root", [](const Arguments& a) -> long { return answer<long>(syscall_pivot_root(a[0], a[1])); }},
#endif
#ifdef SYS_pkey_alloc
    {SYS_pkey_alloc, "pkey_alloc", [](const Arguments& a) -> long { return answer<long>(call_pkey_alloc(a[0], a[1])); }},
#endif
#ifdef SYS_pkey_free
    {SYS_pkey_free, "pkey_free", [](const Arguments& a) -> long { return answer<long>(call_pkey_free(a[0])); }},
#endif
#ifdef SYS_pkey_mprotect
    {SYS_pkey_mprotect, "pkey_mprotect", [](const Arguments& a) -> long { return answer<long>(call_pkey_mprotect(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_poll
    {SYS_poll, "poll", [](const Arguments& a) -> long { return answer<long>(call_poll(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_ppoll
    {SYS_ppoll, "ppoll", [](const Arguments& a) -> long { return answer<long>(call_ppoll(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_prctl
    {SYS_prctl, "prctl", [](const Arguments& a) -> long { return answer<long>(syscall_prctl(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_pread64
    {SYS_pread64, "pread64", [](const Arguments& a) -> long { return answer<long>(syscall_pread64(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_preadv
    {SYS_preadv, "preadv", [](const Arguments& a) -> long { return answer<long>(call_preadv(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_preadv2
    {SYS_preadv2, "preadv2", [](const Arguments& a) -> long { return answer<long>(call_preadv2(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_prlimit64
    {SYS_prlimit64, "prlimit64", [](const Arguments& a) -> long { return answer<long>(syscall_prlimit64(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_process_madvise
    {SYS_process_madvise, "process_madvise", [](const Arguments& a) -> long { return answer<long>(syscall_process_madvise(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_process_mrelease
    {SYS_process_mrelease, "process_mrelease", [](const Arguments& a) -> long { return answer<long>(syscall_process_mrelease(a[0], a[1])); }},
#endif
#ifdef SYS_process_vm_readv
    {SYS_process_vm_readv, "process_vm_readv", [](const Arguments& a) -> long { return answer<long>(call_process_vm_readv(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_process_vm_writev
    {SYS_process_vm_writev, "process_vm_writev", [](const Arguments& a) -> long { return answer<long>(call_process_vm_writev(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_pselect6
    {SYS_pselect6, "pselect6", [](const Arguments& a) -> long { return answer<long>(syscall_pselect6(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_ptrace
    {SYS_ptrace, "ptrace", [](const Arguments& a) -> long { return answer<long>(syscall_ptrace(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_pwrite64
    {SYS_pwrite64, "pwrite64", [](const Arguments& a) -> long { return answer<long>(syscall_pwrite64(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_pwritev
    {SYS_pwritev, "pwritev", [](const Arguments& a) -> long { return answer<long>(call_pwritev(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_pwritev2
    {SYS_pwritev2, "pwritev2", [](const Arguments& a) -> long { return answer<long>(call_pwritev2(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_quotactl
    {SYS_quotactl, "quotactl", [](const Arguments& a) -> long { return answer<long>(call_quotactl(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_quotactl_fd
    {SYS_quotactl_fd, "quotactl_fd", [](const Arguments& a) -> long { return answer<long>(syscall_quotactl_fd(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_read
    {SYS_read, "read", [](const Arguments& a) -> long { return answer<long>(call_read(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_readahead
    {SYS_readahead, "readahead", [](const Arguments& a) -> long { return answer<long>(call_readahead(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_readlink
    {SYS_readlink, "readlink", [](const Arguments& a) -> long { return answer<long>(call_readlink(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_readlinkat
    {SYS_readlinkat, "readlinkat", [](const Arguments& a) -> long { return answer<long>(call_readlinkat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_readv
    {SYS_readv, "readv", [](const Arguments& a) -> long { return answer<long>(call_readv(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_reboot
    {SYS_reboot, "reboot", [](const Arguments& a) -> long { return answer<long>(syscall_reboot(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_recvfrom
    {SYS_recvfrom, "recvfrom", [](const Arguments& a) -> long { return answer<long>(call_recvfrom(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_recvmmsg
    {SYS_recvmmsg, "recvmmsg", [](const Arguments& a) -> long { return answer<long>(call_recvmmsg(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_recvmsg
    {SYS_recvmsg, "recvmsg", [](const Arguments& a) -> long { return answer<long>(call_recvmsg(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_remap_file_pages
    {SYS_remap_file_pages, "remap_file_pages", [](const Arguments& a) -> long { return answer<long>(call_remap_file_pages(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_removexattr
    {SYS_removexattr, "removexattr", [](const Arguments& a) -> long { return answer<long>(call_removexattr(a[0], a[1])); }},
#endif
#ifdef SYS_removexattrat
    {SYS_removexattrat, "removexattrat", [](const Arguments& a) -> long { return answer<long>(syscall_removexattrat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_rename
    {SYS_rename, "rename", [](const Arguments& a) -> long { return answer<long>(call_rename(a[0], a[1])); }},
#endif
#ifdef SYS_renameat
    {SYS_renameat, "renameat", [](const Arguments& a) -> long { return answer<long>(call_renameat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_renameat2
    {SYS_renameat2, "renameat2", [](const Arguments& a) -> long { return answer<long>(call_renameat2(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_request_key
    {SYS_request_key, "request_key", [](const Arguments& a) -> long { return answer<long>(syscall_request_key(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_restart_syscall
    {SYS_restart_syscall, "restart_syscall", [](const Arguments&) -> long { return answer<long>(syscall_restart_syscall()); }},
#endif
#ifdef SYS_rmdir
    {SYS_rmdir, "rmdir", [](const Arguments& a) -> long { return answer<long>(call_rmdir(a[0])); }},
#endif
#ifdef SYS_rseq
    {SYS_rseq, "rseq", [](const Arguments& a) -> long { return answer<long>(syscall_rseq(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_rt_sigaction
    {SYS_rt_sigaction, "rt_sigaction", [](const Arguments& a) -> long { return answer<long>(syscall_rt_sigaction(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_rt_sigpending
    {SYS_rt_sigpending, "rt_sigpending", [](const Arguments& a) -> long { return answer<long>(syscall_rt_sigpending(a[0], a[1])); }},
#endif
#ifdef SYS_rt_sigprocmask
    {SYS_rt_sigprocmask, "rt_sigprocmask", [](const Arguments& a) -> long { return answer<long>(syscall_rt_sigprocmask(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_rt_sigqueueinfo
    {SYS_rt_sigqueueinfo, "rt_sigqueueinfo", [](const Arguments& a) -> long { return answer<long>(syscall_rt_sigqueueinfo(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_rt_sigsuspend
    {SYS_rt_sigsuspend, "rt_sigsuspend", [](const Arguments& a) -> long { return answer<long>(syscall_rt_sigsuspend(a[0], a[1])); }},
#endif
#ifdef SYS_rt_sigtimedwait
    {SYS_rt_sigtimedwait, "rt_sigtimedwait", [](const Arguments& a) -> long { return answer<long>(syscall_rt_sigtimedwait(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_rt_tgsigqueueinfo
    {SYS_rt_tgsigqueueinfo, "rt_tgsigqueueinfo", [](const Arguments& a) -> long { return answer<long>(syscall_rt_tgsigqueueinfo(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_sched_get_priority_max
    {SYS_sched_get_priority_max, "sched_get_priority_max", [](const Arguments& a) -> long { return answer<long>(call_sched_get_priority_max(a[0])); }},
#endif
#ifdef SYS_sched_get_priority_min
    {SYS_sched_get_priority_min, "sched_get_priority_min", [](const Arguments& a) -> long { return answer<long>(call_sched_get_priority_min(a[0])); }},
#endif
#ifdef SYS_sched_getaffinity
    {SYS_sched_getaffinity, "sched_getaffinity", [](const Arguments& a) -> long { return answer<long>(call_sched_getaffinity(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_sched_getattr
    {SYS_sched_getattr, "sched_getattr", [](const Arguments& a) -> long { return answer<long>(syscall_sched_getattr(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_sched_getparam
    {SYS_sched_getparam, "sched_getparam", [](const Arguments& a) -> long { return answer<long>(call_sched_getparam(a[0], a[1])); }},
#endif
#ifdef SYS_sched_getscheduler
    {SYS_sched_getscheduler, "sched_getscheduler", [](const Arguments& a) -> long { return answer<long>(call_sched_getscheduler(a[0])); }},
#endif
#ifdef SYS_sched_rr_get_interval
    {SYS_sched_rr_get_interval, "sched_rr_get_interval", [](const Arguments& a) -> long { return answer<long>(call_sched_rr_get_interval(a[0], a[1])); }},
#endif
#ifdef SYS_sched_setaffinity
    {SYS_sched_setaffinity, "sched_setaffinity", [](const Arguments& a) -> long { return answer<long>(call_sched_setaffinity(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_sched_setattr
    {SYS_sched_setattr, "sched_setattr", [](const Arguments& a) -> long { return answer<long>(syscall_sched_setattr(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_sched_setparam
    {SYS_sched_setparam, "sched_setparam", [](const Arguments& a) -> long { return answer<long>(call_sched_setparam(a[0], a[1])); }},
#endif
#ifdef SYS_sched_setscheduler
    {SYS_sched_setscheduler, "sched_setscheduler", [](const Arguments& a) -> long { return answer<long>(call_sched_setscheduler(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_sched_yield
    {SYS_sched_yield, "sched_yield", [](const Arguments&) -> long { return answer<long>(call_sched_yield()); }},
#endif
#ifdef SYS_seccomp
    {SYS_seccomp, "seccomp", [](const Arguments& a) -> long { return answer<long>(syscall_seccomp(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_select
    {SYS_select, "select", [](const Arguments& a) -> long { return answer<long>(call_select(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_semctl
    {SYS_semctl, "semctl", [](const Arguments& a) -> long { return answer<long>(syscall_semctl(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_semget
    {SYS_semget, "semget", [](const Arguments& a) -> long { return answer<long>(call_semget(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_semop
    {SYS_semop, "semop", [](const Arguments& a) -> long { return answer<long>(call_semop(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_semtimedop
    {SYS_semtimedop, "semtimedop", [](const Arguments& a) -> long { return answer<long>(call_semtimedop(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_sendfile
    {SYS_sendfile, "sendfile", [](const Arguments& a) -> long { return answer<long>(call_sendfile(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_sendmmsg
    {SYS_sendmmsg, "sendmmsg", [](const Arguments& a) -> long { return answer<long>(call_sendmmsg(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_sendmsg
    {SYS_sendmsg, "sendmsg", [](const Arguments& a) -> long { return answer<long>(call_sendmsg(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_sendto
    {SYS_sendto, "sendto", [](const Arguments& a) -> long { return answer<long>(call_sendto(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_set_mempolicy
    {SYS_set_mempolicy, "set_mempolicy", [](const Arguments& a) -> long { return answer<long>(syscall_set_mempolicy(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_set_mempolicy_home_node
    {SYS_set_mempolicy_home_node, "set_mempolicy_home_node", [](const Arguments& a) -> long { return answer<long>(syscall_set_mempolicy_home_node(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_set_robust_list
    {SYS_set_robust_list, "set_robust_list", [](const Arguments& a) -> long { return answer<long>(syscall_set_robust_list(a[0], a[1])); }},
#endif
#ifdef SYS_set_thread_area
    {SYS_set_thread_area, "set_thread_area", [](const Arguments& a) -> long { return answer<long>(syscall_set_thread_area(a[0])); }},
#endif
#ifdef SYS_set_tid_address
    {SYS_set_tid_address, "set_tid_address", [](const Arguments& a) -> long { return answer<long>(syscall_set_tid_address(a[0])); }},
#endif
#ifdef SYS_setdomainname
    {SYS_setdomainname, "setdomainname", [](const Arguments& a) -> long { return answer<long>(call_setdomainname(a[0], a[1])); }},
#endif
#ifdef SYS_setfsgid
    {SYS_setfsgid, "setfsgid", [](const Arguments& a) -> long { return answer<long>(call_setfsgid(a[0])); }},
#endif
#ifdef SYS_setfsuid
    {SYS_setfsuid, "setfsuid", [](const Arguments& a) -> long { return answer<long>(call_setfsuid(a[0])); }},
#endif
#ifdef SYS_setgid
    {SYS_setgid, "setgid", [](const Arguments& a) -> long { return answer<long>(call_setgid(a[0])); }},
#endif
#ifdef SYS_setgroups
    {SYS_setgroups, "setgroups", [](const Arguments& a) -> long { return answer<long>(call_setgroups(a[0], a[1])); }},
#endif
#ifdef SYS_sethostname
    {SYS_sethostname, "sethostname", [](const Arguments& a) -> long { return answer<long>(call_sethostname(a[0], a[1])); }},
#endif
#ifdef SYS_setitimer
    {SYS_setitimer, "setitimer", [](const Arguments& a) -> long { return answer<long>(call_setitimer(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_setns
    {SYS_setns, "setns", [](const Arguments& a) -> long { return answer<long>(call_setns(a[0], a[1])); }},
#endif
#ifdef SYS_setpgid
    {SYS_setpgid, "setpgid", [](const Arguments& a) -> long { return answer<long>(call_setpgid(a[0], a[1])); }},
#endif
#ifdef SYS_setpriority
    {SYS_setpriority, "setpriority", [](const Arguments& a) -> long { return answer<long>(call_setpriority(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_setregid
    {SYS_setregid, "setregid", [](const Arguments& a) -> long { return answer<long>(call_setregid(a[0], a[1])); }},
#endif
#ifdef SYS_setresgid
    {SYS_setresgid, "setresgid", [](const Arguments& a) -> long { return answer<long>(call_setresgid(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_setresuid
    {SYS_setresuid, "setresuid", [](const Arguments& a) -> long { return answer<long>(call_setresuid(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_setreuid
    {SYS_setreuid, "setreuid", [](const Arguments& a) -> long { return answer<long>(call_setreuid(a[0], a[1])); }},
#endif
#ifdef SYS_setrlimit
    {SYS_setrlimit, "setrlimit", [](const Arguments& a) -> long { return answer<long>(call_setrlimit(a[0], a[1])); }},
#endif
#ifdef SYS_setsid
    {SYS_setsid, "setsid", [](const Arguments&) -> long { return answer<long>(call_setsid()); }},
#endif
#ifdef SYS_setsockopt
    {SYS_setsockopt, "setsockopt", [](const Arguments& a) -> long { return answer<long>(call_setsockopt(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_settimeofday
    {SYS_settimeofday, "settimeofday", [](const Arguments& a) -> long { return answer<long>(call_settimeofday(a[0], a[1])); }},
#endif
#ifdef SYS_setuid
    {SYS_setuid, "setuid", [](const Arguments& a) -> long { return answer<long>(call_setuid(a[0])); }},
#endif
#ifdef SYS_setxattr
    {SYS_setxattr, "setxattr", [](const Arguments& a) -> long { return answer<long>(call_setxattr(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_setxattrat
    {SYS_setxattrat, "setxattrat", [](const Arguments& a) -> long { return answer<long>(syscall_setxattrat(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_shmat
    {SYS_shmat, "shmat", [](const Arguments& a) -> long { return answer<long>(call_shmat(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_shmctl
    {SYS_shmctl, "shmctl", [](const Arguments& a) -> long { return answer<long>(call_shmctl(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_shmdt
    {SYS_shmdt, "shmdt", [](const Arguments& a) -> long { return answer<long>(call_shmdt(a[0])); }},
#endif
#ifdef SYS_shmget
    {SYS_shmget, "shmget", [](const Arguments& a) -> long { return answer<long>(call_shmget(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_shutdown
    {SYS_shutdown, "shutdown", [](const Arguments& a) -> long { return answer<long>(call_shutdown(a[0], a[1])); }},
#endif
#ifdef SYS_sigaltstack
    {SYS_sigaltstack, "sigaltstack", [](const Arguments& a) -> long { return answer<long>(call_sigaltstack(a[0], a[1])); }},
#endif
#ifdef SYS_signalfd
    {SYS_signalfd, "signalfd", [](const Arguments& a) -> long { return answer<long>(syscall_signalfd(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_signalfd4
    {SYS_signalfd4, "signalfd4", [](const Arguments& a) -> long { return answer<long>(syscall_signalfd4(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_socket
    {SYS_socket, "socket", [](const Arguments& a) -> long { return answer<long>(call_socket(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_socketpair
    {SYS_socketpair, "socketpair", [](const Arguments& a) -> long { return answer<long>(call_socketpair(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_splice
    {SYS_splice, "splice", [](const Arguments& a) -> long { return answer<long>(call_splice(a[0], a[1], a[2], a[3], a[4], a[5])); }},
#endif
#ifdef SYS_stat
    {SYS_stat, "stat", [](const Arguments& a) -> long { return answer<long>(syscall_stat(a[0], a[1])); }},
#endif
#ifdef SYS_statfs
    {SYS_statfs, "statfs", [](const Arguments& a) -> long { return answer<long>(call_statfs(a[0], a[1])); }},
#endif
#ifdef SYS_statmount
    {SYS_statmount, "statmount", [](const Arguments& a) -> long { return answer<long>(syscall_statmount(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_statx
    {SYS_statx, "statx", [](const Arguments& a) -> long { return answer<long>(call_statx(a[0], a[1], a[2], a[3], a[4])); }},
#endif
#ifdef SYS_swapoff
    {SYS_swapoff, "swapoff", [](const Arguments& a) -> long { return answer<long>(call_swapoff(a[0])); }},
#endif
#ifdef SYS_swapon
    {SYS_swapon, "swapon", [](const Arguments& a) -> long { return answer<long>(call_swapon(a[0], a[1])); }},
#endif
#ifdef SYS_symlink
    {SYS_symlink, "symlink", [](const Arguments& a) -> long { return answer<long>(call_symlink(a[0], a[1])); }},
#endif
#ifdef SYS_symlinkat
    {SYS_symlinkat, "symlinkat", [](const Arguments& a) -> long { return answer<long>(call_symlinkat(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_sync
    {SYS_sync, "sync", [](const Arguments&) -> long { return answer<long>(call_sync()); }},
#endif
#ifdef SYS_sync_file_range
    {SYS_sync_file_range, "sync_file_range", [](const Arguments& a) -> long { return answer<long>(call_sync_file_range(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_syncfs
    {SYS_syncfs, "syncfs", [](const Arguments& a) -> long { return answer<long>(call_syncfs(a[0])); }},
#endif
#ifdef SYS_sysfs
    {SYS_sysfs, "sysfs", [](const Arguments& a) -> long { return answer<long>(syscall_sysfs(a[0])); }},
#endif
#ifdef SYS_sysinfo
    {SYS_sysinfo, "sysinfo", [](const Arguments& a) -> long { return answer<long>(call_sysinfo(a[0])); }},
#endif
#ifdef SYS_syslog
    {SYS_syslog, "syslog", [](const Arguments& a) -> long { return answer<long>(syscall_syslog(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_tee
    {SYS_tee, "tee", [](const Arguments& a) -> long { return answer<long>(call_tee(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_tgkill
    {SYS_tgkill, "tgkill", [](const Arguments& a) -> long { return answer<long>(syscall_tgkill(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_time
    {SYS_time, "time", [](const Arguments& a) -> long { return answer<long>(call_time(a[0])); }},
#endif
#ifdef SYS_timer_create
    {SYS_timer_create, "timer_create", [](const Arguments& a) -> long { return answer<long>(call_timer_create(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_timer_delete
    {SYS_timer_delete, "timer_delete", [](const Arguments& a) -> long { return answer<long>(call_timer_delete(a[0])); }},
#endif
#ifdef SYS_timer_getoverrun
    {SYS_timer_getoverrun, "timer_getoverrun", [](const Arguments& a) -> long { return answer<long>(call_timer_getoverrun(a[0])); }},
#endif
#ifdef SYS_timer_gettime
    {SYS_timer_gettime, "timer_gettime", [](const Arguments& a) -> long { return answer<long>(call_timer_gettime(a[0], a[1])); }},
#endif
#ifdef SYS_timer_settime
    {SYS_timer_settime, "timer_settime", [](const Arguments& a) -> long { return answer<long>(call_timer_settime(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_timerfd_create
    {SYS_timerfd_create, "timerfd_create", [](const Arguments& a) -> long { return answer<long>(call_timerfd_create(a[0], a[1])); }},
#endif
#ifdef SYS_timerfd_gettime
    {SYS_timerfd_gettime, "timerfd_gettime", [](const Arguments& a) -> long { return answer<long>(call_timerfd_gettime(a[0], a[1])); }},
#endif
#ifdef SYS_timerfd_settime
    {SYS_timerfd_settime, "timerfd_settime", [](const Arguments& a) -> long { return answer<long>(call_timerfd_settime(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_times
    {SYS_times, "times", [](const Arguments& a) -> long { return answer<long>(call_times(a[0])); }},
#endif
#ifdef SYS_tkill
    {SYS_tkill, "tkill", [](const Arguments& a) -> long { return answer<long>(syscall_tkill(a[0], a[1])); }},
#endif
#ifdef SYS_truncate
    {SYS_truncate, "truncate", [](const Arguments& a) -> long { return answer<long>(call_truncate(a[0], a[1])); }},
#endif
#ifdef SYS_umask
    {SYS_umask, "umask", [](const Arguments& a) -> long { return answer<long>(call_umask(a[0])); }},
#endif
#ifdef SYS_umount2
    {SYS_umount2, "umount2", [](const Arguments& a) -> long { return answer<long>(call_umount2(a[0], a[1])); }},
#endif
#ifdef SYS_uname
    {SYS_uname, "uname", [](const Arguments& a) -> long { return answer<long>(call_uname(a[0])); }},
#endif
#ifdef SYS_unlink
    {SYS_unlink, "unlink", [](const Arguments& a) -> long { return answer<long>(call_unlink(a[0])); }},
#endif
#ifdef SYS_unlinkat
    {SYS_unlinkat, "unlinkat", [](const Arguments& a) -> long { return answer<long>(call_unlinkat(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_unshare
    {SYS_unshare, "unshare", [](const Arguments& a) -> long { return answer<long>(call_unshare(a[0])); }},
#endif
#ifdef SYS_uselib
    {SYS_uselib, "uselib", [](const Arguments& a) -> long { return answer<long>(syscall_uselib(a[0])); }},
#endif
#ifdef SYS_userfaultfd
    {SYS_userfaultfd, "userfaultfd", [](const Arguments& a) -> long { return answer<long>(syscall_userfaultfd(a[0])); }},
#endif
#ifdef SYS_ustat
    {SYS_ustat, "ustat", [](const Arguments& a) -> long { return answer<long>(syscall_ustat(a[0], a[1])); }},
#endif
#ifdef SYS_utime
    {SYS_utime, "utime", [](const Arguments& a) -> long { return answer<long>(call_utime(a[0], a[1])); }},
#endif
#ifdef SYS_utimensat
    {SYS_utimensat, "utimensat", [](const Arguments& a) -> long { return answer<long>(call_utimensat(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_utimes
    {SYS_utimes, "utimes", [](const Arguments& a) -> long { return answer<long>(call_utimes(a[0], a[1])); }},
#endif
#ifdef SYS_vhangup
    {SYS_vhangup, "vhangup", [](const Arguments&) -> long { return answer<long>(call_vhangup()); }},
#endif
#ifdef SYS_vmsplice
    {SYS_vmsplice, "vmsplice", [](const Arguments& a) -> long { return answer<long>(call_vmsplice(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_wait4
    {SYS_wait4, "wait4", [](const Arguments& a) -> long { return answer<long>(call_wait4(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_waitid
    {SYS_waitid, "waitid", [](const Arguments& a) -> long { return answer<long>(call_waitid(a[0], a[1], a[2], a[3])); }},
#endif
#ifdef SYS_write
    {SYS_write, "write", [](const Arguments& a) -> long { return answer<long>(call_write(a[0], a[1], a[2])); }},
#endif
#ifdef SYS_writev
    {SYS_writev, "writev", [](const Arguments& a) -> long { return answer<long>(call_writev(a[0], a[1], a[2])); }},
#endif
};
