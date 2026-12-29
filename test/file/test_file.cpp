/*****************************************************************************
<GPL_HEADER>

    mstd library
    Copyright (C) 2025-now  Jakob Gamper

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.

<GPL_HEADER>
******************************************************************************/

#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <string>

#include "mstd/file/file.hpp"

namespace
{
    struct TempDir
    {
        std::filesystem::path path;

        explicit TempDir(const std::string &name)
            : path(std::filesystem::temp_directory_path() / name)
        {
            std::filesystem::remove_all(path);
            std::filesystem::create_directories(path);
        }

        ~TempDir()
        {
            std::error_code ec;
            std::filesystem::remove_all(path, ec);
        }

        TempDir(const TempDir &)            = delete;
        TempDir &operator=(const TempDir &) = delete;
    };
}   // namespace

TEST_CASE("File stores its file name", "[file]")
{
    const mstd::File file("some/path.txt", mstd::FileType::RegularFile);
    CHECK(file.fileName() == "some/path.txt");
}

TEST_CASE("File::exists for regular files", "[file]")
{
    TempDir    tmp("mstd_test_file_regular");
    const auto filePath = tmp.path / "regular.txt";

    SECTION("missing file does not exist")
    {
        const mstd::File file(filePath.string(), mstd::FileType::RegularFile);
        CHECK_FALSE(file.exists());
    }

    SECTION("existing file exists")
    {
        std::ofstream(filePath) << "content";
        const mstd::File file(filePath.string(), mstd::FileType::RegularFile);
        CHECK(file.exists());
    }

    SECTION("empty file exists")
    {
        std::ofstream(filePath).flush();
        const mstd::File file(filePath.string(), mstd::FileType::RegularFile);
        CHECK(file.exists());
    }

    SECTION("directory is not a regular file")
    {
        const mstd::File file(tmp.path.string(), mstd::FileType::RegularFile);
        CHECK_FALSE(file.exists());
    }
}

TEST_CASE("File::exists for directories", "[file]")
{
    TempDir tmp("mstd_test_file_directory");

    SECTION("existing directory exists")
    {
        const mstd::File dir(tmp.path.string(), mstd::FileType::Directory);
        CHECK(dir.exists());
    }

    SECTION("missing directory does not exist")
    {
        const mstd::File dir(
            (tmp.path / "missing").string(),
            mstd::FileType::Directory
        );
        CHECK_FALSE(dir.exists());
    }

    SECTION("regular file is not a directory")
    {
        const auto filePath = tmp.path / "regular.txt";
        std::ofstream(filePath) << "content";
        const mstd::File dir(filePath.string(), mstd::FileType::Directory);
        CHECK_FALSE(dir.exists());
    }
}

TEST_CASE("File equality", "[file]")
{
    using mstd::FileType;

    CHECK(mstd::File("a", FileType::RegularFile) ==
          mstd::File("a", FileType::RegularFile));
    CHECK_FALSE(
        mstd::File("a", FileType::RegularFile) ==
        mstd::File("b", FileType::RegularFile)
    );
    CHECK_FALSE(
        mstd::File("a", FileType::RegularFile) ==
        mstd::File("a", FileType::Directory)
    );
}
