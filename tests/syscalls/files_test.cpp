// SPDX-License-Identifier: Apache-2.0
/**
 * @file files_test.cpp
 * @brief files.hpp when the system does what it seldom does.
 *
 * Only what real files cannot be made to do is mocked here, and only the calls that a case is
 * about: the others are real, on a real file. A test expects the values its case is about, and
 * passes over the rest with ignoreOtherParameters().
 */
#include "myproject/files.hpp"

#include <fcntl.h>
#include <unistd.h>

#include <cerrno>

#include "support/check.hpp"
#include "support/temporary.hpp"
#include "syscall_mocks.hpp"

using namespace myproject;

TEST_GROUP_BASE(FilesAndTheSystem, WithMockedCalls) {
    static constexpr int file = 9001, directory = 9002;  // numbers that no real file has here
    Temporary place;
    std::string path;

    void setup() override {
        place.write("file", "old");
        path = (place / "file").string();
    }
    /// After a save that failed: nothing has changed, and nothing is left over.
    void nothing_has_changed() const {
        unmock_calls();
        SAME_TEXT("old", read_file(path).value());
        CHECK_FALSE(std::filesystem::exists(path + ".new"));
    }
};

TEST(FilesAndTheSystem, WhatIsTakenInPartsIsWrittenWhole) {
    mock_calls({"write"});
    const std::string& all = kept(std::string("abcdef"));
    const auto* text = reinterpret_cast<const unsigned char*>(all.data());
    mock().strictOrder();
    mock()
        .expectOneCall("write")
        .withParameter("buf", text, 6)
        .ignoreOtherParameters()
        .andReturnValue(2);
    mock()
        .expectOneCall("write")
        .withParameter("buf", text + 2, 4)
        .ignoreOtherParameters()
        .andReturnValue(-EINTR);
    mock()
        .expectOneCall("write")
        .withParameter("buf", text + 2, 4)
        .ignoreOtherParameters()
        .andReturnValue(4);
    SUCCEEDS(save_file(path, all));
}

TEST(FilesAndTheSystem, AFullDiskLeavesTheOldFile) {
    mock_calls({"write"});
    mock()
        .expectOneCall("write")
        .withParameter("count", 3)
        .ignoreOtherParameters()
        .andReturnValue(2);
    mock()
        .expectOneCall("write")
        .withParameter("count", 1)
        .ignoreOtherParameters()
        .andReturnValue(-ENOSPC);
    SAME_TEXT("writing " + path + ".new: No space left on device", save_file(path, "new").error());
    nothing_has_changed();
}

TEST(FilesAndTheSystem, WhatNeverReachedTheDiskIsNotTaken) {
    for (const char* call : {"fchmod", "fsync", "rename"}) {
        mock_calls({call});
        mock().expectOneCall(call).ignoreOtherParameters().andReturnValue(-EIO);
        HAS_TEXT("Input/output error", save_file(path, "new").error());
        nothing_has_changed();
    }
}

TEST(FilesAndTheSystem, NorIsWhatOnlyCloseTellsOf) {
    mock_calls({"open", "fchmod", "write", "fsync", "close"});
    mock().expectOneCall("open").ignoreOtherParameters().andReturnValue(file);
    mock().expectOneCall("fchmod").ignoreOtherParameters();
    mock().expectOneCall("write").ignoreOtherParameters().andReturnValue(3);
    mock().expectOneCall("fsync").ignoreOtherParameters();
    mock().expectOneCall("close").withParameter("fd", file).andReturnValue(-EDQUOT);
    HAS_TEXT("Disk quota exceeded", save_file(path, "new").error());
    nothing_has_changed();
}

// No test without a mock can see this one: what was not brought to the disk is missing only after
// a loss of power. First the content, then the name that leads to it, then the directory with that.
TEST(FilesAndTheSystem, EachStepIsOnTheDiskBeforeTheNext) {
    mock_calls({"open", "write", "fchmod", "fsync", "close", "rename"});
    const std::string draft = path + ".new";
    const std::string parent = place.path().string();
    mock().strictOrder();
    mock()
        .expectOneCall("open")
        .withParameter("path", draft.c_str())
        .withParameter("flags", O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC)
        .withParameter("mode", 0600)
        .andReturnValue(file);
    mock().expectOneCall("fchmod").withParameter("fd", file).ignoreOtherParameters();
    mock()
        .expectOneCall("write")
        .withParameter("fd", file)
        .ignoreOtherParameters()
        .andReturnValue(3);
    mock().expectOneCall("fsync").withParameter("fd", file);
    mock().expectOneCall("close").withParameter("fd", file);
    mock()
        .expectOneCall("rename")
        .withParameter("oldpath", draft.c_str())
        .withParameter("newpath", path.c_str());
    mock()
        .expectOneCall("open")
        .withParameter("path", parent.c_str())
        .withParameter("flags", O_RDONLY | O_DIRECTORY | O_CLOEXEC)
        .andReturnValue(directory);
    mock().expectOneCall("fsync").withParameter("fd", directory);
    mock().expectOneCall("close").withParameter("fd", directory);
    SUCCEEDS(save_file(path, "new"));
}

TEST(FilesAndTheSystem, ASaveThatMayNotOutliveThePowerSaysSo) {
    mock_calls({"fsync"});
    mock().expectOneCall("fsync").ignoreOtherParameters();
    mock().expectOneCall("fsync").ignoreOtherParameters().andReturnValue(-EIO);
    SAME_TEXT(path + " is saved, but may not be on the disk: Input/output error",
              save_file(path, "new").error());
    unmock_calls();
    SAME_TEXT("new", read_file(path).value());
}

TEST(FilesAndTheSystem, ReadingGoesOnAfterASignal) {
    mock_calls({"read"});
    const std::string& part = kept(std::string("abc"));
    mock().strictOrder();
    mock().expectOneCall("read").ignoreOtherParameters().andReturnValue(-EINTR);
    mock()
        .expectOneCall("read")
        .withOutputParameterReturning("buf", part.data(), 3)
        .ignoreOtherParameters()
        .andReturnValue(3);
    mock().expectOneCall("read").ignoreOtherParameters().andReturnValue(0);
    SAME_TEXT("abc", read_file(path).value());
}

TEST(FilesAndTheSystem, NoMoreFilesCanBeOpened) {
    mock_calls({"open"});
    mock()
        .expectOneCall("open")
        .withParameter("path", path.c_str())
        .withParameter("flags", O_RDONLY | O_CLOEXEC)
        .andReturnValue(-EMFILE);
    SAME_TEXT("opening " + path + ": Too many open files", read_file(path).error());
}
