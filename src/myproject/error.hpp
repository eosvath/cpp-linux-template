// SPDX-License-Identifier: Apache-2.0
/**
 * @file error.hpp
 * @brief How this project reports what went wrong.
 *
 * What can be expected to fail while running (a full disk, a socket nobody
 * answers) returns a Result, so that the caller must look. Exceptions are left
 * for what means that the program cannot do its job, and end in main().
 */
#pragma once

#include <expected>
#include <string>
#include <system_error>
#include <utility>

/** @brief Everything of this project. */
namespace myproject {

/**
 * @brief A value, or the reason there is none.
 * @tparam T What a success carries; `void` when there is nothing to carry.
 */
template <typename T>
using Result = std::expected<T, std::string>;

/** @brief Makes the failing side of a Result. */
inline std::unexpected<std::string> failure(std::string why) {
    return std::unexpected<std::string>(std::move(why));
}

/**
 * @brief Describes a failed system call.
 * @param what  What was being done, such as "opening /etc/hosts".
 * @param error The error number, as `errno` had it.
 */
inline std::string system_failure(const std::string& what, int error) {
    return what + ": " + std::system_category().message(error);  // strerror() is for one thread
}

}  // namespace myproject
