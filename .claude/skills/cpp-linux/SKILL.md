---
name: cpp-linux
description: How to write, test and check C++ on Linux to a high standard - strict build, CppUTest with CppUMock mocks of every system call through the linker's --wrap, crash tests that kill a program before each of its system calls, sanitizers, valgrind, gcov coverage, clang-tidy and cppcheck, Doxygen. Use when starting a C++ project on Linux, writing or testing C++ code that makes system calls, mocking system calls, or improving the tests, analysis or coverage of a C++ project.
---

# C++ on Linux

The template https://github.com/eosvath/cpp-linux-template has all of this ready. For a new project copy
it and run `tools/rename.sh NAME`. For an existing one take what it lacks: `mocks/`,
`tests/support/killing.hpp`, `cmake/Analyze.cmake`, the presets.

## Order of work

1. Write the code so that every program is a library and a `main()` of a few lines.
2. Test each piece as it is written: plain build, then the sanitizer build.
3. Before a commit: `ctest`, sanitizers, `analyze`, `docs`. Before a release: coverage and valgrind too.
4. Commit when a piece works and its checks have passed, with the reason in the message.
5. When the code changes, its tests, comments and documents change in the same commit.

Report what was run and what it said. A check that was skipped is named as skipped.

## Code

- C++23, warnings as errors: `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor -Wold-style-cast`.
- What can be expected to fail returns `std::expected`; exceptions mean the program cannot go on.
- Descriptors, memory and locks have an owner that lets go of them (`UniqueFd`).
- After every system call think of: the error, `EINTR`, half of what was asked, and `errno` being changed
  by the next call or by a destructor before it is read.
- Comments say why, and what a caller must know. Every parameter that Doxygen lists is described.

## Which test

Take the first that can show it:

1. **Real calls** in a temporary directory, on a loopback socket, in a namespace of its own.
2. **Mocks**, for what cannot be had for real: a full disk, a signal, half a write, the order of `fsync()` and
   `rename()`.
3. **A kill at every step**, for whatever must be whole or counted once after a crash.
4. **Random operations against a simple model** with a printed seed, for anything that keeps books.

Every important test must have been seen to fail: break the code once, or keep a careless version beside
it as a control. Test the migration of old files and databases with a file in the old format. Before you
believe a log, look at its date.

## Mocks of system calls

`mocks/` has every Linux system call, made by `tools/make_syscall_mocks.py` from the definitions in
`mocks/syscalls.def`. The linker's `--wrap` puts them in; the code under test is never changed for a test.

- The mock has every parameter, by the name and with the type of the call's definition, and hands each of
  them to CppUMock. Never write one that leaves some out.
- A test expects the values that its case is about with `withParameter()`, and passes over the others with
  `ignoreOtherParameters()`. Whenever a value matters to the case, it is expected.
- Name only the calls that the case needs: `mock_calls({"write"})`. The others stay real.
- Answers are the kernel's: a result, or `-ENOSPC`; the mock makes -1 and `errno` of it.
- In a project that needs few calls, write or copy the mocks of those only.

What goes wrong when one writes such mocks, all of it handled in `mocks/syscall_mocks.cpp`:

- Declare them as `extern "C" decltype(::open) __real_open, __wrap_open`, so that a wrong parameter does
  not compile.
- CppUMock keeps only a pointer to expected bytes and output values. Let them live until the end of the
  test (`kept()`).
- Most calls are declared `noexcept`, and CppUMock fails by an exception, which would end the program. Give
  it a reporter that uses `TestTerminatorWithoutExceptions`.
- With `_FORTIFY_SOURCE` the compiler calls `__read_chk`, `__open_2` and others; with 64-bit offsets
  `open64`, `lseek64`. Wrap those names too.
- `sigset_t` is 128 bytes, of which the kernel reads 8. Compare `_NSIG / 8`.
- Mocks must work before `main()`, after it, and inside `malloc()`: no constructors, no memory.
- `vfork()` cannot be wrapped as it returns twice; let it be `fork()`.
- `--wrap` reaches only what is linked in statically, and not the C library's calls of itself.

## Killed at every step

`killed_before({"program", "argument"}, n)` runs a program under `ptrace` and kills it before its n-th call
that may change something. Loop over n until it comes to its end. After each, check what is left, and that the
next run copes with it. Keep a careless program as a control that must be caught. LeakSanitizer does not
work under `ptrace`: `ASAN_OPTIONS=detect_leaks=0`. It cannot show a loss of power; for that, check the order
of `fsync()` with mocks.

## Finding what is wrong

- **Sanitizers** (`-fsanitize=address,undefined`): with every test run while developing.
- **valgrind** with `--track-origins=yes --track-fds=yes`: for values never set and descriptors never closed.
  A suppression names the library's function, with a line that says why, and is never wider than needed.
  Where a test forks a copy that ends halfway on purpose, add `--child-silent-after-fork=yes`.
- **clang-tidy** with whole families on, and a reason beside each check that is off; **cppcheck** with
  `--enable=all --inconclusive --check-level=exhaustive`. Repair the code before thinking of `NOLINT`.
- **gcov and gcovr**, built with `-O0 -fprofile-update=atomic`: a line that no test runs is a question. Do not
  write tests for the number. Killed programs write no counts, so leave the crash test out.
- **On a live system**, compare with a second, independent source, to the byte where that can be. Read the
  source before and after your own figure: the figure must lie between, and a sum over hours has no bias.
- **For hours** (a soak), with random events from a seed that is printed, and one line of JSON after each round
  with memory, threads and open files. What a short test cannot show is there: slow growth, and rare moments.

When a long run fails, find out first whether the program or the test is wrong, and prove it: ask for the
same thing many times over, and see whether a figure goes on growing or stops. Growth that stops is not a
leak. Often it is `malloc()`, which keeps for each thread the memory of its longest answer:
`MALLOC_ARENA_MAX=2` and a fixed `MALLOC_MMAP_THRESHOLD_` give it back. SQLite keeps a file open that it may
not close while another connection holds a lock on it. Keep the raw logs that published figures come from.

## Pitfalls of the build

- Mocks belong in an object library, or the linker may look through them too early.
- `<linux/ptrace.h>` and `<sys/ptrace.h>` do not go together; nor do `<linux/mount.h>` and `<sys/mount.h>`.
- CppUTest redefines `new`; define `CPPUTEST_MEM_LEAK_DETECTION_DISABLED` where large libraries are
  included, and let the sanitizer look for leaks.
- When sources are copied to another machine for the build, give changed files the time of now, or Ninja may
  leave them out.
