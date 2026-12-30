// SPDX-License-Identifier: Apache-2.0
/**
 * @file unique_fd.hpp
 * @brief A file descriptor that closes itself.
 */
#pragma once

#include <unistd.h>

#include <utility>

namespace myproject {

/** @brief Owns one file descriptor, as std::unique_ptr owns memory. */
class UniqueFd {
public:
    UniqueFd() = default;
    /** @brief Takes over `fd`; -1 means none. */
    explicit UniqueFd(int fd) noexcept : fd_(fd) {}
    ~UniqueFd() { reset(); }

    UniqueFd(const UniqueFd&) = delete;
    UniqueFd& operator=(const UniqueFd&) = delete;
    UniqueFd(UniqueFd&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
    UniqueFd& operator=(UniqueFd&& other) noexcept {
        if (this != &other) {
            reset(std::exchange(other.fd_, -1));
        }
        return *this;
    }

    /** @brief The descriptor, still owned by this object. */
    [[nodiscard]] int get() const noexcept { return fd_; }
    /** @brief Whether there is a descriptor. */
    explicit operator bool() const noexcept { return fd_ >= 0; }

    /** @brief Closes what is held and takes over `fd` in its place. */
    void reset(int fd = -1) noexcept {
        if (fd_ >= 0) {
            ::close(fd_);
        }
        fd_ = fd;
    }
    /** @brief Closes what is held. For what was written: a false, with `errno`, says it is lost. */
    [[nodiscard]] bool close() noexcept {
        const int fd = std::exchange(fd_, -1);
        return fd < 0 || ::close(fd) == 0;  // never twice: after an error, too, it is closed
    }

private:
    int fd_ = -1;
};

}  // namespace myproject
