// SPDX-License-Identifier: Apache-2.0
/** @file program_test.cpp @brief The program, called as a function. */
#include "myproject/program.hpp"

#include <sys/wait.h>

#include <cstdlib>
#include <sstream>

#include "myproject/files.hpp"
#include "support/check.hpp"
#include "support/temporary.hpp"

using namespace myproject;

TEST_GROUP(Program) {
    Temporary place;
    std::istringstream input;
    std::ostringstream errors;
};

TEST(Program, SavesWhatItReads) {
    input.str("one\ntwo\n");
    LONGS_EQUAL(0, run_program({(place / "file").string()}, input, errors));
    SAME_TEXT("one\ntwo\n", read_file(place / "file").value());
    SAME_TEXT("", errors.str());
}

TEST(Program, SaysHowItIsUsed) {
    LONGS_EQUAL(2, run_program({}, input, errors));
    LONGS_EQUAL(2, run_program({"one", "two"}, input, errors));
    LONGS_EQUAL(2, run_program({"--help"}, input, errors));
    HAS_TEXT("usage: myproject FILE", errors.str());
}

TEST(Program, SaysWhyItFailed) {
    LONGS_EQUAL(1, run_program({"/no/such/file"}, input, errors));
    SAME_TEXT("myproject: writing /no/such/file.new: No such file or directory\n", errors.str());
}

TEST(Program, SavesNothingWhenItCouldNotReadAll) {
    place.write("file", "old");
    input.str("half of what there wa");
    input.setstate(std::ios::badbit);
    LONGS_EQUAL(1, run_program({(place / "file").string()}, input, errors));
    SAME_TEXT("old", read_file(place / "file").value());
}

// --- As a program of its own ---

namespace {
/// Runs a line of the shell, and gives what it ended with.
int ended_with(const std::string& line) {
    const int status = std::system(line.c_str());
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}
}  // namespace

TEST(Program, IsOne) {
    const std::string file = (place / "file").string();
    LONGS_EQUAL(0, ended_with("echo hello | " MYPROJECT " " + file));
    SAME_TEXT("hello\n", read_file(file).value());
    LONGS_EQUAL(2, ended_with(MYPROJECT " 2> /dev/null"));
}

#ifndef __SANITIZE_ADDRESS__  // which needs more memory than any limit
TEST(Program, SaysWhenThereIsNotEnoughMemory) {
    place.write("file", "old");
    const std::string file = (place / "file").string(), errors_file = (place / "errors").string();
    LONGS_EQUAL(
        1, ended_with("ulimit -v 32768; head -c 40000000 /dev/zero 2> /dev/null | " MYPROJECT " " +
                      file + " 2> " + errors_file));
    SAME_TEXT("myproject: std::bad_alloc\n", read_file(errors_file).value());
    SAME_TEXT("old", read_file(file).value());
}
#endif
