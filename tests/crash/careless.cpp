// SPDX-License-Identifier: Apache-2.0
/**
 * @file careless.cpp
 * @brief Saves to a file as one should not: it empties the file, and then writes it.
 *
 * The crash test must catch this one. If it does not, it proves nothing about the real program.
 */
#include <fcntl.h>
#include <unistd.h>

#include <string>
#include <string_view>

/** @brief Writes the second argument, in two parts, to the file that the first one names. */
int main(int argc, char** argv) {
    if (argc != 3) {
        return 2;
    }
    const std::string_view content = argv[2];
    const auto half = content.size() / 2;
    const int file = ::open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    const bool done = ::write(file, content.data(), half) >= 0 &&
                      ::write(file, content.data() + half, content.size() - half) >= 0;
    return done ? 0 : 1;
}
