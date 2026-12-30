// SPDX-License-Identifier: Apache-2.0
/** @file files.cpp @brief Implementation of files.hpp. */
#include "myproject/files.hpp"

#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include <array>
#include <cerrno>
#include <cstddef>

#include "myproject/unique_fd.hpp"

namespace myproject {
namespace {

/// Writes all of it: one write() may take a part only, or none when a signal comes.
bool write_all(int file, std::string_view content) {
    while (!content.empty()) {
        const auto written = ::write(file, content.data(), content.size());
        if (written >= 0) {
            content.remove_prefix(static_cast<std::size_t>(written));
        } else if (errno != EINTR) {
            return false;
        }
    }
    return true;
}

// These two return the error number, or 0. They take it from `errno` before their files are closed,
// which may change it.

/// A file's name is an entry of its directory, which is on the disk only after this.
int settle_directory(const std::filesystem::path& directory) {
    const UniqueFd opened(::open(directory.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC));
    return opened && ::fsync(opened.get()) == 0 ? 0 : errno;
}

/// Makes a new file with this content, and has it on the disk when it succeeds.
int write_draft(const std::filesystem::path& draft, const struct stat* old,
                std::string_view content) {
    // While the draft of a private file has not its permissions yet, nobody else may open it.
    const mode_t mode = old == nullptr ? 0666 : 0600;
    UniqueFd file(::open(draft.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, mode));
    const bool done = file &&
                      (old == nullptr || ::fchmod(file.get(), old->st_mode & 07777U) == 0) &&
                      write_all(file.get(), content) && ::fsync(file.get()) == 0 &&
                      file.close();  // where some file systems tell of a failed write
    return done ? 0 : errno;
}

}  // namespace

Result<std::string> read_file(const std::filesystem::path& path) {
    const UniqueFd file(::open(path.c_str(), O_RDONLY | O_CLOEXEC));
    if (!file) {
        return failure(system_failure("opening " + path.string(), errno));
    }
    std::string content;
    std::array<char, 16384> part{};
    for (;;) {
        const auto got = ::read(file.get(), part.data(), part.size());
        if (got > 0) {
            content.append(part.data(), static_cast<std::size_t>(got));
        } else if (got == 0) {
            return content;
        } else if (errno != EINTR) {
            return failure(system_failure("reading " + path.string(), errno));
        }
    }
}

Result<void> save_file(const std::filesystem::path& path, std::string_view content) {
    std::filesystem::path draft = path;
    draft += ".new";
    struct stat old{};
    const bool existed = ::stat(path.c_str(), &old) == 0;
    ::unlink(draft.c_str());  // one may be left of a run that was killed
    if (const int error = write_draft(draft, existed ? &old : nullptr, content); error != 0) {
        ::unlink(draft.c_str());
        return failure(system_failure("writing " + draft.string(), error));
    }
    if (::rename(draft.c_str(), path.c_str()) != 0) {
        const int error = errno;
        ::unlink(draft.c_str());
        return failure(system_failure("replacing " + path.string(), error));
    }
    if (const int error = settle_directory(path.has_parent_path() ? path.parent_path() : ".");
        error != 0) {
        return failure(
            system_failure(path.string() + " is saved, but may not be on the disk", error));
    }
    return {};
}

}  // namespace myproject
