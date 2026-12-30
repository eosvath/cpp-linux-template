// SPDX-License-Identifier: Apache-2.0
/** @file check.hpp @brief What CppUTest lacks for our types. */
#pragma once

#include <cstddef>
#include <string>

#include <CppUTest/TestHarness.h>

/** @brief Behind #SUCCEEDS. */
template <typename Result>
void succeeds(const Result& result, const char* file, std::size_t line) {
    if (!result) {
        UtestShell::getCurrent()->fail(result.error().c_str(), file, line);
    }
}
/** @brief Checks that a Result is a success, and shows the reason when it is none. */
#define SUCCEEDS(result) succeeds(result, __FILE__, __LINE__)

/** @brief Behind #SAME_NUMBER: a function, so that the types convert without casts. */
inline void same_number(long long expected, long long actual, const char* file, std::size_t line) {
    UtestShell::getCurrent()->assertLongLongsEqual(expected, actual, nullptr, file, line);
}
/** @brief Compares two numbers of any integer types. */
#define SAME_NUMBER(expected, actual)                                                       \
    same_number(static_cast<long long>(expected), static_cast<long long>(actual), __FILE__, \
                __LINE__)
/** @brief Compares two texts of any string types. */
#define SAME_TEXT(expected, actual) \
    STRCMP_EQUAL(std::string(expected).c_str(), std::string(actual).c_str())
/** @brief Checks that a text has another one in it. */
#define HAS_TEXT(part, whole) STRCMP_CONTAINS(std::string(part).c_str(), std::string(whole).c_str())
