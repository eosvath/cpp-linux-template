// SPDX-License-Identifier: Apache-2.0
/** @file killing.hpp @brief Kills a program just before a chosen one of its system calls. */
#pragma once

#include <signal.h>
#include <sys/ptrace.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

/** @brief How a run under killed_before() came to its end. */
struct Killed {
    int calls = 0;           ///< Telling calls it began, the one it was killed at included.
    bool to_its_end = true;  ///< Whether it ended by itself, before it came to the chosen call.
    int code = 0;            ///< What it ended with, if so.
};

/**
 * @brief Whether a system call leaves everything outside the program as it is.
 *
 * To die before such a call or before the next one that is telling is the same.
 */
inline bool changes_nothing(std::uint64_t call) {
    switch (call) {
        case SYS_read:
        case SYS_pread64:
        case SYS_close:
        case SYS_lseek:
        case SYS_fstat:
        case SYS_newfstatat:
        case SYS_statx:
        case SYS_getdents64:
        case SYS_readlinkat:
        case SYS_faccessat:
        case SYS_faccessat2:
        case SYS_mmap:
        case SYS_munmap:
        case SYS_mremap:
        case SYS_mprotect:
        case SYS_madvise:
        case SYS_brk:
        case SYS_futex:
        case SYS_ppoll:
        case SYS_epoll_pwait:
        case SYS_epoll_ctl:
        case SYS_rt_sigaction:
        case SYS_rt_sigprocmask:
        case SYS_getrandom:
        case SYS_clock_gettime:
        case SYS_clock_nanosleep:
        case SYS_getpid:
        case SYS_gettid:
        case SYS_geteuid:
        case SYS_getuid:
        case SYS_uname:
        case SYS_sysinfo:
        case SYS_prlimit64:
        case SYS_sched_yield:
        case SYS_sched_getaffinity:
        case SYS_rseq:
        case SYS_set_robust_list:
        case SYS_eventfd2:
        case SYS_epoll_create1:
#ifdef __x86_64__
        case SYS_stat:
        case SYS_lstat:
        case SYS_access:
        case SYS_readlink:
        case SYS_poll:
        case SYS_epoll_wait:
        case SYS_arch_prctl:
#endif
            return true;
        default:
            return false;
    }
}

/** @brief Where to begin counting. */
enum class CountFrom {
    its_start,  ///< When the program has been loaded: any program will do.
    its_word,   ///< When it calls ready_to_be_killed(), so that its preparations are left out.
};

/** @brief What a program calls to say that from here on its system calls count. */
inline void ready_to_be_killed() {
    ::raise(SIGSTOP);
}

/**
 * @brief Runs a program, and kills it before it makes its n-th system call.
 *
 * A program changes what outlives it by system calls. So what it leaves behind
 * when it dies at any moment at all is what it leaves when it is killed before
 * one of them: tried at each, no moment is left out. (The exception is a file
 * mapped into memory and written there. And a loss of power is another matter:
 * what was not brought to the disk by fsync() is still there after a kill.)
 *
 * Counted are the calls of its first thread that may change something. The chosen
 * call itself is not carried out: the kernel turns back at its door when the one
 * who asks is to die.
 *
 * @param command The program and its arguments.
 * @param n       Which of these calls, from 1 on; 0 for none.
 * @param start   From where to count.
 */
inline Killed killed_before(const std::vector<std::string>& command, int n,
                            CountFrom start = CountFrom::its_start) {
    std::vector<char*> words;
    for (const std::string& word : command) {
        words.push_back(const_cast<char*>(word.c_str()));
    }
    words.push_back(nullptr);
    const pid_t child = ::fork();
    if (child == 0) {
        ::ptrace(PTRACE_TRACEME, 0, nullptr, nullptr);
        ::execv(words[0], words.data());
        ::_exit(127);
    }
    Killed result;
    bool counting = start == CountFrom::its_start;
    int status = 0;
    const auto wait = [&] {
        if (::waitpid(child, &status, 0) != child) {
            throw std::runtime_error("the program to be killed is lost");
        }
    };
    wait();  // it stops when the program has been loaded
    ::ptrace(PTRACE_SETOPTIONS, child, nullptr, PTRACE_O_EXITKILL | PTRACE_O_TRACESYSGOOD);
    for (long pass_on = 0; WIFSTOPPED(status);) {
        ::ptrace(counting ? PTRACE_SYSCALL : PTRACE_CONT, child, nullptr, pass_on);
        wait();
        pass_on = 0;
        if (!WIFSTOPPED(status)) {
            break;
        }
        if (!counting && WSTOPSIG(status) == SIGSTOP) {
            counting = true;
        } else if (WSTOPSIG(status) == (SIGTRAP | 0x80)) {
            __ptrace_syscall_info call{};
            ::ptrace(PTRACE_GET_SYSCALL_INFO, child, sizeof(call), &call);
            if (call.op == PTRACE_SYSCALL_INFO_ENTRY && !changes_nothing(call.entry.nr) &&
                ++result.calls == n) {
                ::kill(child, SIGKILL);
                result.to_its_end = false;
            }
        } else if (WSTOPSIG(status) != SIGTRAP) {
            pass_on = WSTOPSIG(status);
        }
        if (!result.to_its_end) {
            wait();
        }
    }
    result.code = WIFEXITED(status) ? WEXITSTATUS(status) : -WTERMSIG(status);
    return result;
}
