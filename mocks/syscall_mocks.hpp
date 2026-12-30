// SPDX-License-Identifier: Apache-2.0
/**
 * @file syscall_mocks.hpp
 * @brief Every Linux system call, answered by CppUMock when a test asks for that.
 *
 * Real calls are the better test wherever one can make them do what is needed:
 * a mock only repeats what its author believes about the kernel. This is for
 * the rest: a disk that is full, a call that is interrupted, a time that never
 * comes.
 *
 * The linker's `--wrap=open` turns every call of open() in what is linked in
 * statically into one of `__wrap_open`, which is in syscall_mocks.cpp. It goes
 * on to the real one, unless the test has said mock_calls({"open"}). So neither
 * the code under test nor its other calls need to know of any of this.
 *
 * Each mock hands CppUMock every parameter, by the name and with the type of
 * the manual page. A test expects the values its case is about, and passes
 * over the rest with ignoreOtherParameters():
 *
 *     mock_calls({"open"});
 *     mock().expectOneCall("open").withParameter("path", "/etc/x")
 *         .ignoreOtherParameters().andReturnValue(-EMFILE);
 *
 * | In the manual page | In the test |
 * |---|---|
 * | `int fd`, and enumerations | `.withParameter("fd", 3)` |
 * | `const char *path` | `.withParameter("path", "/etc/x")` |
 * | `const void buf[count]`, `const struct tm *t` | `.withParameter("buf", bytes_of(value), size)` |
 * | `void buf[count]`, `struct stat *statbuf` | `.withOutputParameterReturning("statbuf", &value, sizeof(value))` |
 * | what is read and written, such as `off_t *offset` | either of these two, or both |
 * | `void *addr` | `.withParameter("addr", pointer)` |
 * | `int (*fn)(void *)` | `.withParameter("fn", reinterpret_cast<void (*)()>(fn))` |
 * | `char *const argv[]` | `.withParameterOfType("char *const []", "argv", argv)`: compares the texts |
 *
 * syscalls.def has them all. Calls that libc has no function for are mocked by
 * the same names, and are found behind `syscall(SYS_name, ...)`.
 *
 * A call answers as the kernel does: with its result, or with the negative
 * error number, which the mock turns into -1 and `errno` as libc would. Two
 * more follow from that: getpriority() and nice() answer 20 minus the result,
 * and _exit(), exit() and exit_group() end the test, as they may not return.
 */
#pragma once

#include <initializer_list>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

#include <CppUTest/TestHarness.h>

#include <CppUTestExt/MockSupport.h>

/**
 * @brief From here to the end of the test, these calls of this thread go to CppUMock.
 * @param names Names of system calls, 32 at most. "syscall" stands for every number of syscall()
 *              that is not named itself, and is expected as `syscall(number, arg1 ... arg6)`.
 *
 * Then a call that is not expected fails the test. All other calls, and those
 * of other threads, still reach the system.
 */
void mock_calls(std::initializer_list<std::string_view> names);

/** @brief Every call reaches the system again. */
void unmock_calls();

/** @brief The bytes of a value, as withParameter() takes them for what a pointer points to. */
template <typename T>
const unsigned char* bytes_of(const T& value) {
    return reinterpret_cast<const unsigned char*>(&value);
}

/** @brief Base of a TEST_GROUP that mocks: at the end all that was expected must have come. */
struct WithMockedCalls : Utest {
    /** @brief Runs after each test, also one that failed in the middle. */
    void teardown() override {
        unmock_calls();
        mock().checkExpectations();
        mock().clear();
        mock().removeAllComparatorsAndCopiers();
    }

    /**
     * @brief Keeps a value until the end of the test, and gives the place where it is.
     *
     * For what withParameter() is given with a size, and withOutputParameterReturning():
     * CppUMock notes where the value is and looks at it when the call comes. One that a
     * helper had on its stack would be gone by then.
     */
    template <typename T>
    const T& kept(T value) {
        const auto place = std::make_shared<const T>(std::move(value));
        kept_.push_back(place);
        return *place;
    }

private:
    std::vector<std::shared_ptr<const void>> kept_;
};
