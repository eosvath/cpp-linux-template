// SPDX-License-Identifier: Apache-2.0
/** @file main.cpp @brief The program: hands over to myproject::run_program(). */
#include <exception>
#include <iostream>

#include "myproject/program.hpp"

/** @brief Ends with what run_program() says, or with 1 when it is out of memory or the like. */
int main(int argc, char** argv) {
    try {
        return myproject::run_program({argv + 1, argv + argc}, std::cin, std::cerr);
    } catch (const std::exception& error) {
        std::cerr << "myproject: " << error.what() << '\n';
        return 1;
    }
}
