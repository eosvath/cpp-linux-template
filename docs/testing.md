# Testing {#testing}

[TOC]

## Which test for what {#which}

Take the first that can show what you want to know:

1. **A real call.** Most failures can be had for real: a file that is not there, a limit of open files, a
   socket nobody answers. A real call also finds what you believe wrongly about the system.
2. **A mock**, for what cannot be had: a full disk, a signal at the wrong moment, a write that takes
   half, or an order of calls that matters only when the power fails. A mock repeats what its author
   believes, so read the manual page first.
3. **A kill** at every step, for a program that must leave things whole whatever happens to it.

A test that cannot fail proves nothing. For each important one, break the code once and see it fail; or
keep a wrong version beside it for good, as `tests/crash/careless.cpp`.

## Mocks {#mocks}

Link the test program with `syscall_mocks`, derive the test group from `WithMockedCalls`, and name the
calls that are to be mocked:

```cpp
TEST_GROUP_BASE(Clock, WithMockedCalls) {};

TEST(Clock, WaitsAgainAfterASignal) {
    mock_calls({"nanosleep"});
    const timespec& rest = kept(timespec{.tv_sec = 1, .tv_nsec = 0});
    mock().expectOneCall("nanosleep").withOutputParameterReturning("rem", &rest, sizeof(rest))
        .ignoreOtherParameters().andReturnValue(-EINTR);
    mock().expectOneCall("nanosleep").withParameter("duration", bytes_of(rest), sizeof(rest))
        .ignoreOtherParameters();
    wait_seconds(3);
}
```

- **Names and types** are those of the call's definition; `mocks/syscalls.def` lists all of them, and
  syscall_mocks.hpp says how each kind of parameter is expected.
- **Expect what the case is about** and pass over the rest with `ignoreOtherParameters()`. A test that
  expects everything breaks with every change that does not matter.
- **Answer as the kernel does**: the result, or the negative error number. The mock makes -1 and
  `errno` of it. Where a library function reports its errors in another way, the mock does so too.
- **Keep what CppUMock is to compare.** It notes where the expected bytes are, not what they are. For
  values of a helper function use `kept()`, which holds them until the test ends.
- **A call without a function in the C library** is mocked by its own name and found behind
  `syscall(SYS_name, ...)`. `mock_calls({"syscall"})` takes all numbers that are not named.
- **Threads:** only the thread that called mock_calls() is answered by the mocks.
- **What is not reached:** calls that the C library makes inside itself, such as the `write` of
  `fwrite()`, and those of shared libraries. The linker replaces calls only in what it links.

A call that is not expected fails the test; so does one that never comes.

### When Linux gets a new call {#new_calls}

`tools/make_syscall_mocks.py --check`, which ctest runs as well, names the numbers of this machine's
kernel headers that have no mock. Add the definition from the manual page to `mocks/syscalls.def`, run
the script without `--check`, and the mock and its test are there.

## Killed at every step {#crash}

A program changes what outlives it by system calls only. So `tests/support/killing.hpp` runs it under
`ptrace`, kills it with `SIGKILL` just before its first call that may change something, then before its
second, and so on until it comes to its end. No moment is left out, and nothing depends on luck.

`killed_before(command, n)` takes any program. When its preparations are not of interest, let it call
`ready_to_be_killed()` and count from there with `CountFrom::its_word`.

What it cannot show is a loss of power: after a kill, what was written but not yet brought to the disk by
`fsync()` is still there. That order of steps is checked with mocks and `mock().strictOrder()`.

## Coverage {#coverage}

`coverage` fails below 90 % of lines, 80 % of branches and 100 % of functions; the numbers are in
`tests/CMakeLists.txt`. Branches that only an exception takes into clean-up code are left out, as no line
of the source shows them. A line that no test runs is a question, not a number to be raised: either a case
is missing, or the line is not needed.
