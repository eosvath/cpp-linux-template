// SPDX-License-Identifier: Apache-2.0
/** @file program.cpp @brief Implementation of program.hpp. */
#include "myproject/program.hpp"

#include <istream>
#include <iterator>
#include <ostream>

#include "myproject/files.hpp"

namespace myproject {

int run_program(const std::vector<std::string>& arguments, std::istream& input,
                std::ostream& errors) {
    if (arguments.size() != 1 || arguments[0].starts_with('-')) {
        errors << "usage: myproject FILE\n"
                  "Saves standard input to FILE when it has read all of it, or leaves FILE as it "
                  "is.\n";
        return 2;
    }
    const std::string content(std::istreambuf_iterator<char>(input), {});
    if (input.bad()) {
        errors << "myproject: standard input cannot be read\n";
        return 1;
    }
    if (const auto saved = save_file(arguments[0], content); !saved) {
        errors << "myproject: " << saved.error() << '\n';
        return 1;
    }
    return 0;
}

}  // namespace myproject
