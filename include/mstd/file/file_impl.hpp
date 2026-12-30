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

#ifndef __MSTD__FILE__FILE_IMPL_HPP__
#define __MSTD__FILE__FILE_IMPL_HPP__

#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <utility>

#include "file.hpp"

namespace mstd
{
    /**
     * @brief constructs a File object with the given file name
     *
     * @param fileName the name of the file
     * @param fileType the type of the file (e.g., RegularFile or Directory)
     */
    inline File::File(std::string fileName, FileType fileType)
        : _fileName(std::move(fileName)), _fileType(fileType)
    {
    }

    /**
     * @brief constructs a RegularFile object with the given file name
     *
     * @param fileName the name of the regular file
     */
    inline RegularFile::RegularFile(std::string fileName)
        : File(std::move(fileName), FileType::RegularFile)
    {
    }

    /**
     * @brief constructs a Directory object with the given file name
     *
     * @param fileName the name of the directory
     */
    inline Directory::Directory(std::string fileName)
        : File(std::move(fileName), FileType::Directory)
    {
    }

    /**
     * @brief retrieves the RegularFile object if this File represents a regular
     * file
     *
     * @return std::optional containing the RegularFile object if applicable,
     * std::nullopt otherwise
     */
    inline std::optional<RegularFile> File::regularFile() const
    {
        if (_fileType == FileType::RegularFile)
            return RegularFile(_fileName);

        return std::nullopt;
    }

    /**
     * @brief retrieves the Directory object if this File represents a directory
     *
     * @return std::optional containing the Directory object if applicable,
     * std::nullopt otherwise
     */
    inline std::optional<Directory> File::directory() const
    {
        if (_fileType == FileType::Directory)
            return Directory(_fileName);

        return std::nullopt;
    }

    /**
     * @brief retrieves the status of the file
     *
     * @return FileStatus indicating the current status of the file
     */
    inline FileStatus File::status() const
    {
        std::error_code errorCode;

        const auto statusResult = std::filesystem::status(_fileName, errorCode);

        if (statusResult.type() == std::filesystem::file_type::not_found)
        {
            // ec is cleared or ENOENT, both fine
            return FileStatus::NotFound;
        }

        if (errorCode)
        {
            // permission denied, loops, etc.
            return FileStatus::NotAccessible;
        }

        switch (_fileType)
        {
            case FileType::RegularFile:
            {
                if (!std::filesystem::is_regular_file(statusResult))
                    return FileStatus::WrongType;
                std::ifstream file(_fileName);
                return file.good() ? FileStatus::Ok : FileStatus::NotAccessible;
            }
            case FileType::Directory:
            {
                if (!std::filesystem::is_directory(statusResult))
                    return FileStatus::WrongType;

                errorCode.clear();
                static_cast<void>(
                    std::filesystem::directory_iterator(_fileName, errorCode)
                );
                return errorCode ? FileStatus::NotAccessible : FileStatus::Ok;
            }
        }

        std::unreachable();
    }

    /**
     * @brief checks if the file name is present in the filesystem
     *
     * @return true if the file name exists, false otherwise
     */
    inline bool File::isFileNamePresent() const
    {
        return std::filesystem::exists(_fileName);
    }

    /**
     * @brief combines this directory with another file to form a new path
     *
     * @param file the file to combine with this directory
     * @return File representing the combined path
     */
    inline RegularFile Directory::operator/(const RegularFile &file) const
    {
        return RegularFile(
            std::filesystem::path(get_fileName()) / file.get_fileName()
        );
    }

    /**
     * @brief combines this directory with another directory to form a new path
     *
     * @param dir the directory to combine with this directory
     * @return Directory representing the combined path
     */
    inline Directory Directory::operator/(const Directory &dir) const
    {
        return Directory(
            std::filesystem::path(get_fileName()) / dir.get_fileName()
        );
    }

    /**
     * @brief checks if the file exists as a directory in the filesystem
     *
     * @return true if the directory exists, false otherwise
     */
    inline bool File::existsAsDirectory() const
    {
        return _fileType == FileType::Directory && status() == FileStatus::Ok;
    }

    /**
     * @brief checks if the regular file exists in the filesystem
     *
     * @return true if the regular file exists, false otherwise
     */
    inline bool File::existsAsRegularFile() const
    {
        return _fileType == FileType::RegularFile && status() == FileStatus::Ok;
    }

}   // namespace mstd

#endif   // __MSTD__FILE__FILE_IMPL_HPP__
