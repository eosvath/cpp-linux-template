// SPDX-License-Identifier: Apache-2.0
/**
 * @file crash_test.cpp
 * @brief The program is killed before every system call by which it changes anything. Whatever the
 *        moment, the file must hold all of the old content or all of the new.
 */
#include <set>

#include "myproject/files.hpp"
#include "support/check.hpp"
#include "support/killing.hpp"
#include "support/temporary.hpp"

using namespace myproject;

TEST_GROUP(Crash) {
    static constexpr const char* before = "the old content";
    static constexpr const char* after = "the content that is new";
    Temporary place;

    /// What the file holds after a run that was killed at any one of its calls.
    std::set<std::string> found_after_each(const std::vector<std::string>& command) const {
        std::set<std::string> found;
        for (int n = 1;; ++n) {
            place.write("file", before);
            const Killed killed = killed_before(command, n);
            found.insert(read_file(place / "file").value());
            if (killed.to_its_end) {
                LONGS_EQUAL(0, killed.code);
                SAME_TEXT(after, read_file(place / "file").value());
                CHECK_TEXT(n > 3, "it was hardly ever killed");
                return found;
            }
            // Nothing that a killed run leaves may stop the next one.
            SUCCEEDS(save_file(place / "file", after));
            CHECK_FALSE(std::filesystem::exists(place / "file.new"));
        }
    }
};

TEST(Crash, TheFileIsTheOldOneOrTheNewOne) {
    place.write("input", after);
    const std::string line =
        "exec " MYPROJECT " " + (place / "file").string() + " < " + (place / "input").string();
    const auto found = found_after_each({"/bin/sh", "-c", line});
    CHECK(found == (std::set<std::string>{before, after}));
}

TEST(Crash, AndThisTestSeesOneThatIsCareless) {
    const auto found = found_after_each({CARELESS, (place / "file").string(), after});
    CHECK(found.contains(""));             // emptied, and not written yet
    CHECK(found.contains("the content"));  // half of it
}
