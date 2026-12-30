# A start for C++ on Linux

A small C++23 project that already has what a serious one needs on its first day: a strict build, four
kinds of tests, **mocks for every Linux system call**, sanitizers, valgrind, coverage, static analysis
and a reference made from the comments. Take it, give it your name, and replace the example.

The example is a program that saves its input to a file, all of it or nothing: small enough to read in
a few minutes, and with enough that can go wrong to show what each kind of test is for.

## Start

You need CMake 3.25, Ninja, CppUTest 4 and a compiler with C++23's `std::expected`, such as GCC 13. It
was built and tested with GCC 15 and Clang 21 on Ubuntu 26.04. On Ubuntu or Debian:

```bash
sudo apt install cmake ninja-build g++ cpputest pkg-config clang-tidy clang-format cppcheck gcovr doxygen graphviz valgrind
```

Use this repository as a template (the green button on GitHub), then in your copy:

```bash
tools/rename.sh weather_station
```
```bash
cmake --preset plain && cmake --build --preset plain && ctest --preset plain
```

## What is in it

| Where | What |
|---|---|
| `src/` | The code: a library, and a `main()` of a few lines, so that tests can link all but `main()` |
| `tests/unit/` | What the code does, on the real system |
| `tests/syscalls/` | What it does when the system does what it seldom does: a full disk, a signal, half a write |
| `tests/crash/` | The program is killed before each of its system calls; the file must be whole every time |
| `mocks/` | CppUMock mocks of all system calls, by the names and types of their definitions |
| `tests/mocks/` | One test for each mock, and tests of how they behave |
| `docs/` | [How to test](docs/testing.md), and the settings of the reference |
| `.claude/skills/cpp-linux/` | The same way of working, written down for Claude Code |

## Everything it checks

| Command | Finds |
|---|---|
| `ctest --preset plain` | what is wrong in the code |
| `cmake --preset sanitize && cmake --build --preset sanitize && ctest --preset sanitize` | memory misused or lost, undefined behaviour |
| `cmake --preset coverage && cmake --build --preset coverage --target coverage` | what no test runs; pages in `build-coverage/coverage` |
| `cmake --build --preset plain --target analyze` | what clang-tidy and cppcheck have to say |
| `cmake --build --preset plain --target docs` | comments that no longer fit; pages in `build/docs/html` |
| `ctest --test-dir build -T memcheck -E "crash\|up_to_date"` | values never set, descriptors never closed (valgrind) |

Each fails when it finds anything, so that nothing has to be read when all is well.

## Mocks for every system call

```cpp
TEST(FilesAndTheSystem, AFullDiskLeavesTheOldFile) {
    mock_calls({"write"});
    mock().expectOneCall("write").withParameter("count", 3).ignoreOtherParameters().andReturnValue(2);
    mock().expectOneCall("write").withParameter("count", 1).ignoreOtherParameters().andReturnValue(-ENOSPC);
    SAME_TEXT("writing " + path + ".new: No space left on device", save_file(path, "new").error());
    nothing_has_changed();
}
```

Only the calls that a test names are mocked, and only until it ends; all others reach the system. The
code under test is not changed for it, as the linker's `--wrap` puts the mocks in place. They cover 306
functions of the C library and 367 numbers behind `syscall()`, which is all that Linux 7.0 has on
x86-64 and arm64, but for a few that no program calls. [How to use them](docs/testing.md#mocks).

To use them in another project, take the directory `mocks/`, add it with `add_subdirectory(mocks)` and
link the test program with `syscall_mocks`.

## Licence

Apache 2.0, see [LICENSE](LICENSE). What you make from it is yours.
