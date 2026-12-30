// SPDX-License-Identifier: Apache-2.0
/** @file temporary.hpp @brief A directory for one test. */
#pragma once

#include <stdlib.h>

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

/** @brief An empty directory that is removed with all in it. */
class Temporary {
public:
    Temporary() {
        std::string name = (std::filesystem::temp_directory_path() / "myproject-XXXXXX").string();
        if (::mkdtemp(name.data()) == nullptr) {
            throw std::runtime_error("no temporary directory");
        }
        path_ = name;
    }
    ~Temporary() {
        std::error_code ignored;
        std::filesystem::remove_all(path_, ignored);
    }
    Temporary(const Temporary&) = delete;
    Temporary& operator=(const Temporary&) = delete;

    std::filesystem::path operator/(const std::string& name) const { return path_ / name; }

    /** @brief Writes a file and the directories it is in. */
    void write(const std::string& name, const std::string& text) const {
        std::filesystem::create_directories((path_ / name).parent_path());
        std::ofstream(path_ / name, std::ios::binary) << text;
    }
    const std::filesystem::path& path() const { return path_; }

private:
    std::filesystem::path path_;
};
