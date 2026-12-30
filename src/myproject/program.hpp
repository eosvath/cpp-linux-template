// SPDX-License-Identifier: Apache-2.0
/**
 * @file program.hpp
 * @brief What the program does, apart from being one: the tests call this without starting it.
 */
#pragma once

#include <iosfwd>
#include <string>
#include <vector>

namespace myproject {

/**
 * @brief Saves what it reads to the file it is told.
 * @param arguments What stands behind the program's name.
 * @param input     What to save, up to its end.
 * @param errors    Where to say what went wrong.
 * @return What the program ends with: 0, 1 when it could not be saved, 2 when it was called wrongly.
 */
int run_program(const std::vector<std::string>& arguments, std::istream& input,
                std::ostream& errors);

}  // namespace myproject
