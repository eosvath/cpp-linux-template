// SPDX-License-Identifier: Apache-2.0
/** @file main.cpp @brief Runs the tests of the program it is linked into. */
#include <CppUTest/CommandLineTestRunner.h>

/** @brief CppUTest reads the arguments: -v names each test, -sg GROUP and -sn NAME choose. */
int main(int argc, char** argv) {
    // CppUTest's library still puts its own `new` into the program; this puts the usual one back.
    // Lost memory is looked for by the sanitizer build and by valgrind.
    MemoryLeakWarningPlugin::turnOffNewDeleteOverloads();
    return CommandLineTestRunner::RunAllTests(argc, argv);
}
