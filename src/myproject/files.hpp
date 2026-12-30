// SPDX-License-Identifier: Apache-2.0
/**
 * @file files.hpp
 * @brief Whole files, read and written at once.
 */
#pragma once

#include <filesystem>
#include <string>
#include <string_view>

#include "myproject/error.hpp"

namespace myproject {

/** @brief All that is in a file. */
Result<std::string> read_file(const std::filesystem::path& path);

/**
 * @brief Puts new content into a file, so that it always holds all of the old or all of the new.
 *
 * That is so for whoever reads it meanwhile, and also when the program is killed or the power
 * fails half-way: the content is first written to a draft beside the file, `path` + ".new", which
 * then takes the file's name in one step. When this returns a success, the new content is on the
 * disk. When it returns a failure, the file is as it was, unless the very last step has failed,
 * which the reason says: then it is there, and may not survive a loss of power.
 *
 * For one writer at a time. Keeps the permissions of a file that exists, but not its owner. A
 * symbolic link is replaced by the file and not followed.
 */
Result<void> save_file(const std::filesystem::path& path, std::string_view content);

}  // namespace myproject
