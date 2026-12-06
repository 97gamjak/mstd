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
#include <cstddef>
#include <string>
#include <type_traits>
#include <vector>

#include "mstd/utils/members.hpp"

namespace
{
    // strong index type exposing .get()
    struct AtomIndex
    {
        std::size_t value;

        [[nodiscard]] constexpr std::size_t get() const noexcept
        {
            return value;
        }
    };

    // a different strong index type that is not allowed for the getters
    struct OtherIndex
    {
        std::size_t value;

        [[nodiscard]] constexpr std::size_t get() const noexcept
        {
            return value;
        }
    };

    template <typename Class, typename Index>
    concept CanGetValues = requires(Class &c, Index i) { c.get_values(i); };

    class Container
    {
       private:
        std::vector<int>         _values{10, 20, 30};
        std::vector<std::string> _names{"a", "b", "c"};

       public:
        GETTER_INDEX(_values, std::size_t, AtomIndex)
        CONST_GETTER_INDEX(_names, std::size_t)
    };

}   // namespace

TEST_CASE("GETTER_INDEX accepts integers", "[utils][members]")
{
    Container c;

    REQUIRE(c.get_values(std::size_t{1}) == 20);
    REQUIRE(c.get_values(2) == 30);   // int literal is interchangeable
}

TEST_CASE("GETTER_INDEX accepts strong index types", "[utils][members]")
{
    Container c;

    REQUIRE(c.get_values(AtomIndex{0}) == 10);
    REQUIRE(c.get_values(AtomIndex{2}) == 30);
}

TEST_CASE("GETTER_INDEX non-const getter returns mutable reference",
          "[utils][members]")
{
    Container c;

    c.get_values(AtomIndex{1}) = 99;
    REQUIRE(c.get_values(std::size_t{1}) == 99);
    STATIC_REQUIRE(
        std::is_same_v<decltype(c.get_values(std::size_t{0})), int &>
    );
}

TEST_CASE("GETTER_INDEX const getter on const object", "[utils][members]")
{
    const Container c;

    REQUIRE(c.get_values(std::size_t{0}) == 10);
    REQUIRE(c.get_values(AtomIndex{2}) == 30);
    // int is passed by value
    STATIC_REQUIRE(
        std::is_same_v<decltype(c.get_values(std::size_t{0})), int>
    );
}

TEST_CASE("CONST_GETTER_INDEX returns const reference for large types",
          "[utils][members]")
{
    Container c;

    REQUIRE(c.get_names(std::size_t{1}) == "b");
    STATIC_REQUIRE(std::is_same_v<
                   decltype(c.get_names(std::size_t{0})),
                   const std::string &>);
}

TEST_CASE("GETTER_INDEX rejects disallowed index types", "[utils][members]")
{
    STATIC_REQUIRE(CanGetValues<Container, std::size_t>);
    STATIC_REQUIRE(CanGetValues<Container, AtomIndex>);
    STATIC_REQUIRE_FALSE(CanGetValues<Container, OtherIndex>);
    STATIC_REQUIRE_FALSE(CanGetValues<Container, double>);
}
