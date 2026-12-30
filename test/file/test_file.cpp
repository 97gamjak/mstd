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
#include <type_traits>
#include <unistd.h>

#include "mstd/file/file.hpp"

namespace
{
    namespace fs = std::filesystem;

    using mstd::FileStatus;
    using mstd::FileType;

    struct TempDir
    {
        fs::path path;

        explicit TempDir(const std::string &name)
            : path(fs::temp_directory_path() / name)
        {
            std::error_code ec;
            fs::permissions(path, fs::perms::owner_all, ec);
            fs::remove_all(path, ec);
            fs::create_directories(path);
        }

        ~TempDir()
        {
            std::error_code ec;
            fs::permissions(path, fs::perms::owner_all, ec);
            fs::permissions(path / "locked", fs::perms::owner_all, ec);
            fs::remove_all(path, ec);
        }

        TempDir(const TempDir &)            = delete;
        TempDir &operator=(const TempDir &) = delete;
    };

    bool runningAsRoot() { return ::geteuid() == 0; }
}   // namespace

TEST_CASE("File stores its file name", "[file]")
{
    CHECK(mstd::File("some/path.txt", FileType::RegularFile).get_fileName() ==
          "some/path.txt");
    CHECK(mstd::RegularFile("a.txt").get_fileName() == "a.txt");
    CHECK(mstd::Directory("some/dir").get_fileName() == "some/dir");
}

TEST_CASE("File::status for regular files", "[file]")
{
    TempDir    tmp("mstd_test_file_regular");
    const auto filePath = (tmp.path / "regular.txt").string();

    SECTION("missing file is NotFound")
    {
        CHECK(
            mstd::File(filePath, FileType::RegularFile).status() ==
            FileStatus::NotFound
        );
    }

    SECTION("existing file is Ok")
    {
        std::ofstream(filePath) << "content";
        CHECK(
            mstd::File(filePath, FileType::RegularFile).status() ==
            FileStatus::Ok
        );
    }

    SECTION("empty file is Ok")
    {
        std::ofstream(filePath).flush();
        CHECK(
            mstd::File(filePath, FileType::RegularFile).status() ==
            FileStatus::Ok
        );
    }

    SECTION("directory is WrongType")
    {
        CHECK(
            mstd::File(tmp.path.string(), FileType::RegularFile).status() ==
            FileStatus::WrongType
        );
    }

    SECTION("path below a regular file is NotFound")
    {
        std::ofstream(filePath) << "content";
        CHECK(
            mstd::File(filePath + "/child", FileType::RegularFile).status() ==
            FileStatus::NotFound
        );
    }

    SECTION("unreadable file is NotAccessible")
    {
        if (runningAsRoot())
            SKIP("permissions are not enforced for root");

        std::ofstream(filePath) << "content";
        fs::permissions(filePath, fs::perms::none);
        CHECK(
            mstd::File(filePath, FileType::RegularFile).status() ==
            FileStatus::NotAccessible
        );
    }
}

TEST_CASE("File::status for directories", "[file]")
{
    TempDir tmp("mstd_test_file_directory");

    SECTION("existing directory is Ok")
    {
        CHECK(
            mstd::File(tmp.path.string(), FileType::Directory).status() ==
            FileStatus::Ok
        );
    }

    SECTION("missing directory is NotFound")
    {
        CHECK(
            mstd::File((tmp.path / "missing").string(), FileType::Directory)
                .status() == FileStatus::NotFound
        );
    }

    SECTION("regular file is WrongType")
    {
        const auto filePath = (tmp.path / "regular.txt").string();
        std::ofstream(filePath) << "content";
        CHECK(
            mstd::File(filePath, FileType::Directory).status() ==
            FileStatus::WrongType
        );
    }

    SECTION("unlistable directory is NotAccessible")
    {
        if (runningAsRoot())
            SKIP("permissions are not enforced for root");

        const auto dir = tmp.path / "locked";
        fs::create_directory(dir);
        fs::permissions(dir, fs::perms::none);
        CHECK(
            mstd::File(dir.string(), FileType::Directory).status() ==
            FileStatus::NotAccessible
        );
    }
}

TEST_CASE("RegularFile and Directory helper types", "[file]")
{
    TempDir    tmp("mstd_test_file_helpers");
    const auto filePath = (tmp.path / "regular.txt").string();
    std::ofstream(filePath) << "content";

    SECTION("RegularFile")
    {
        CHECK(mstd::RegularFile(filePath).status() == FileStatus::Ok);
        CHECK(
            mstd::RegularFile(tmp.path.string()).status() ==
            FileStatus::WrongType
        );
        CHECK(
            mstd::RegularFile((tmp.path / "nope").string()).status() ==
            FileStatus::NotFound
        );
    }

    SECTION("Directory")
    {
        CHECK(mstd::Directory(tmp.path.string()).status() == FileStatus::Ok);
        CHECK(mstd::Directory(filePath).status() == FileStatus::WrongType);
        CHECK(
            mstd::Directory((tmp.path / "nope").string()).status() ==
            FileStatus::NotFound
        );
    }

    SECTION("behave like the equivalent File")
    {
        CHECK(mstd::RegularFile(filePath) ==
              mstd::File(filePath, FileType::RegularFile));
        CHECK(mstd::Directory(filePath) ==
              mstd::File(filePath, FileType::Directory));
        CHECK_FALSE(
            mstd::RegularFile(filePath) ==
            mstd::File(filePath, FileType::Directory)
        );
    }
}

TEST_CASE("File equality", "[file]")
{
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

TEST_CASE("File::regularFile", "[file]")
{
    SECTION("returns a RegularFile for a regular file type")
    {
        const mstd::File file("a.txt", FileType::RegularFile);

        const auto regular = file.regularFile();
        REQUIRE(regular.has_value());
        CHECK(regular->get_fileName() == "a.txt");
    }

    SECTION("returns nullopt for a directory type")
    {
        const mstd::File file("some/dir", FileType::Directory);

        CHECK_FALSE(file.regularFile().has_value());
    }
}

TEST_CASE("File::directory", "[file]")
{
    SECTION("returns a Directory for a directory type")
    {
        const mstd::File file("some/dir", FileType::Directory);

        const auto dir = file.directory();
        REQUIRE(dir.has_value());
        CHECK(dir->get_fileName() == "some/dir");
    }

    SECTION("returns nullopt for a regular file type")
    {
        const mstd::File file("a.txt", FileType::RegularFile);

        CHECK_FALSE(file.directory().has_value());
    }
}

TEST_CASE("File::regularFile and File::directory on derived types", "[file]")
{
    CHECK(mstd::RegularFile("a.txt").regularFile().has_value());
    CHECK_FALSE(mstd::RegularFile("a.txt").directory().has_value());
    CHECK(mstd::Directory("d").directory().has_value());
    CHECK_FALSE(mstd::Directory("d").regularFile().has_value());
}

TEST_CASE("File::isFileNamePresent", "[file]")
{
    TempDir tmp("mstd_test_file_present");

    SECTION("true for an existing regular file")
    {
        const auto filePath = (tmp.path / "present.txt").string();
        std::ofstream(filePath) << "content";

        CHECK(mstd::File(filePath, FileType::RegularFile).isFileNamePresent());
    }

    SECTION("true for an existing directory")
    {
        CHECK(mstd::File(tmp.path.string(), FileType::Directory)
                  .isFileNamePresent());
    }

    SECTION("false for a missing path")
    {
        const auto missing = (tmp.path / "missing.txt").string();

        CHECK_FALSE(
            mstd::File(missing, FileType::RegularFile).isFileNamePresent()
        );
    }

    SECTION("does not check the file type")
    {
        CHECK(mstd::File(tmp.path.string(), FileType::RegularFile)
                  .isFileNamePresent());
    }

    SECTION("works for the derived types")
    {
        const auto filePath = (tmp.path / "derived.txt").string();
        std::ofstream(filePath) << "content";

        CHECK(mstd::RegularFile(filePath).isFileNamePresent());
        CHECK(mstd::Directory(tmp.path.string()).isFileNamePresent());
        CHECK_FALSE(
            mstd::Directory((tmp.path / "nope").string()).isFileNamePresent()
        );
    }
}

TEST_CASE("File has a virtual destructor", "[file]")
{
    STATIC_CHECK(std::has_virtual_destructor_v<mstd::File>);
    STATIC_CHECK(std::has_virtual_destructor_v<mstd::RegularFile>);
    STATIC_CHECK(std::has_virtual_destructor_v<mstd::Directory>);
}

TEST_CASE("Directory::operator/", "[file]")
{
    const mstd::Directory dir("some/dir");

    SECTION("joins the directory and the file name")
    {
        const auto result = dir / mstd::RegularFile("a.txt");

        CHECK(result.get_fileName() == "some/dir/a.txt");
    }

    SECTION("keeps the file type of the right operand")
    {
        CHECK((dir / mstd::RegularFile("a.txt")).get_fileType() ==
              FileType::RegularFile);
        CHECK((dir / mstd::Directory("sub")).get_fileType() ==
              FileType::Directory);
    }

    SECTION("can be chained through directories")
    {
        const auto result =
            dir / mstd::Directory("sub") / mstd::RegularFile("b.txt");

        CHECK(result.get_fileName() == "some/dir/sub/b.txt");
    }

    SECTION("an absolute right operand replaces the directory")
    {
        CHECK((dir / mstd::RegularFile("/abs/a.txt")).get_fileName() ==
              "/abs/a.txt");
    }

    SECTION("the result can be checked against the filesystem")
    {
        TempDir tmp("mstd_test_file_operator_div");
        std::ofstream((tmp.path / "x.txt").string()) << "content";

        const auto result =
            mstd::Directory(tmp.path.string()) / mstd::RegularFile("x.txt");

        CHECK(result.status() == FileStatus::Ok);
    }
}

TEST_CASE("File::existsAsRegularFile", "[file]")
{
    TempDir    tmp("mstd_test_file_exists_regular");
    const auto filePath = (tmp.path / "regular.txt").string();

    SECTION("true for an existing regular file")
    {
        std::ofstream(filePath) << "content";

        CHECK(mstd::File(filePath, FileType::RegularFile).existsAsRegularFile());
        CHECK(mstd::RegularFile(filePath).existsAsRegularFile());
    }

    SECTION("false for a missing file")
    {
        CHECK_FALSE(
            mstd::File(filePath, FileType::RegularFile).existsAsRegularFile()
        );
    }

    SECTION("false if the file type is Directory")
    {
        std::ofstream(filePath) << "content";

        CHECK_FALSE(
            mstd::File(filePath, FileType::Directory).existsAsRegularFile()
        );
    }

    SECTION("false if the path is a directory")
    {
        CHECK_FALSE(mstd::File(tmp.path.string(), FileType::RegularFile)
                        .existsAsRegularFile());
    }
}

TEST_CASE("File::existsAsDirectory", "[file]")
{
    TempDir    tmp("mstd_test_file_exists_dir");
    const auto dirPath = (tmp.path / "sub").string();

    SECTION("true for an existing directory")
    {
        fs::create_directories(dirPath);

        CHECK(mstd::File(dirPath, FileType::Directory).existsAsDirectory());
        CHECK(mstd::Directory(dirPath).existsAsDirectory());
    }

    SECTION("false for a missing directory")
    {
        CHECK_FALSE(
            mstd::File(dirPath, FileType::Directory).existsAsDirectory()
        );
    }

    SECTION("false if the file type is RegularFile")
    {
        fs::create_directories(dirPath);

        CHECK_FALSE(
            mstd::File(dirPath, FileType::RegularFile).existsAsDirectory()
        );
    }

    SECTION("false if the path is a regular file")
    {
        const auto filePath = (tmp.path / "regular.txt").string();
        std::ofstream(filePath) << "content";

        CHECK_FALSE(
            mstd::File(filePath, FileType::Directory).existsAsDirectory()
        );
    }
}

TEST_CASE("Directory::operator/ returns the type of the right operand", "[file]")
{
    const mstd::Directory dir("some/dir");

    STATIC_CHECK(std::is_same_v<
                 decltype(dir / std::declval<mstd::RegularFile>()),
                 mstd::RegularFile>);
    STATIC_CHECK(std::is_same_v<
                 decltype(dir / std::declval<mstd::Directory>()),
                 mstd::Directory>);

    SECTION("directory operand yields a Directory that can be joined further")
    {
        const mstd::Directory result = dir / mstd::Directory("sub");

        CHECK(result.get_fileName() == "some/dir/sub");
        CHECK(result.get_fileType() == FileType::Directory);
    }

    SECTION("regular file operand yields a RegularFile")
    {
        const mstd::RegularFile result = dir / mstd::RegularFile("a.txt");

        CHECK(result.get_fileName() == "some/dir/a.txt");
        CHECK(result.get_fileType() == FileType::RegularFile);
    }
}
