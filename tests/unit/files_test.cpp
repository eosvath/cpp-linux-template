// SPDX-License-Identifier: Apache-2.0
/** @file files_test.cpp @brief files.hpp, with real files. */
#include "myproject/files.hpp"

#include <sys/stat.h>

#include "support/check.hpp"
#include "support/temporary.hpp"

using namespace myproject;
namespace fs = std::filesystem;

TEST_GROUP(Files) {
    Temporary place;

    /// How many files are there: none but the wanted ones may be left behind.
    [[nodiscard]] long files() const {
        return std::distance(fs::directory_iterator(place.path()), fs::directory_iterator());
    }
    static mode_t mode(const fs::path& path) {
        struct stat found{};
        LONGS_EQUAL(0, ::stat(path.c_str(), &found));
        return found.st_mode & 07777U;
    }
};

TEST(Files, WhatIsSavedIsRead) {
    using namespace std::string_literals;
    // Nothing, zero bytes within, and more than one read() fetches.
    for (const std::string& content : {""s, "a\0b\n"s, std::string(100'000, 'x')}) {
        SUCCEEDS(save_file(place / "file", content));
        SAME_TEXT(content, read_file(place / "file").value());
        SAME_NUMBER(content.size(), read_file(place / "file").value().size());
        SAME_NUMBER(1, files());
    }
}

TEST(Files, PermissionsStayAsTheyWere) {
    place.write("private", "old");
    ::chmod((place / "private").c_str(), 0640);
    SUCCEEDS(save_file(place / "private", "new"));
    SAME_NUMBER(0640, mode(place / "private"));
}

TEST(Files, ANewFileIsAsTheUserWantsNewFiles) {
    const mode_t before = ::umask(027);
    const auto saved = save_file(place / "new", "");
    ::umask(before);
    SUCCEEDS(saved);
    SAME_NUMBER(0640, mode(place / "new"));
}

TEST(Files, ADraftOfARunThatWasKilledIsInNobodysWay) {
    place.write("file.new", "half of a longer text that nobody finished");
    SUCCEEDS(save_file(place / "file", "new"));
    SAME_TEXT("new", read_file(place / "file").value());
    SAME_NUMBER(1, files());
}

TEST(Files, AFailureSaysWhatAndWhy) {
    SAME_TEXT("opening /no/such/file: No such file or directory",
              read_file("/no/such/file").error());
    HAS_TEXT("Is a directory", read_file(place.path()).error());
    SAME_TEXT("writing /no/such/file.new: No such file or directory",
              save_file("/no/such/file", "").error());
}

TEST(Files, ADirectoryIsNotReplaced) {
    fs::create_directory(place / "directory");
    HAS_TEXT("replacing ", save_file(place / "directory", "new").error());
    CHECK(fs::is_directory(place / "directory"));
    SAME_NUMBER(1, files());
}
