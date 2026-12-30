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

#ifndef __MSTD__FILE__FILE_HPP__
#define __MSTD__FILE__FILE_HPP__

#include <cstdint>
#include <string>

#include "mstd/enum.hpp"
#include "mstd/utils.hpp"

namespace mstd
{

#define FILE_TYPE(X) X(RegularFile) X(Directory)

    MSTD_ENUM(FileType, std::uint8_t, FILE_TYPE);

#undef FILE_TYPE

#define FILE_STATUS(X) X(Ok) X(NotFound) X(WrongType) X(NotAccessible)

    MSTD_ENUM(FileStatus, std::uint8_t, FILE_STATUS);

#undef FILE_STATUS

    class RegularFile;
    class Directory;

    /**
     * @brief Represents a file in the filesystem.
     */
    class File
    {
       private:
        std::string _fileName;
        FileType    _fileType;

       public:
        explicit File(std::string fileName, FileType fileType);
        virtual ~File() = default;

        [[nodiscard]]
        std::optional<RegularFile> regularFile() const;

        [[nodiscard]]
        std::optional<Directory> directory() const;

        [[nodiscard]]
        FileStatus status() const;

        [[nodiscard]]
        constexpr bool operator==(const File &other) const = default;

        [[nodiscard]]
        bool isFileNamePresent() const;

        [[nodiscard]]
        bool existsAsRegularFile() const;

        [[nodiscard]]
        bool existsAsDirectory() const;

        CONST_GETTER(_fileName);
        CONST_GETTER(_fileType);
    };

    /**
     * @brief Represents a regular file in the filesystem.
     */
    class RegularFile : public File
    {
       public:
        explicit RegularFile(std::string fileName);
    };

    /**
     * @brief Represents a directory in the filesystem.
     */
    class Directory : public File
    {
       public:
        explicit Directory(std::string fileName);

        [[nodiscard]]
        RegularFile operator/(const RegularFile &file) const;

        [[nodiscard]]
        Directory operator/(const Directory &dir) const;
    };
}   // namespace mstd

#ifndef __MSTD__FILE__FILE_IMPL_HPP__
#include "file_impl.hpp"   // IWYU pragma: export
#endif

#endif   // __MSTD__FILE__FILE_HPP__
