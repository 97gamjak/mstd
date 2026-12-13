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
#include <string>
#include <type_traits>
#include <vector>

#include "mstd/utils/members.hpp"

namespace
{
    class Counter
    {
       private:
        int         _count = 1;
        double      _sum   = 0.5;
        std::string _text  = "a";
        std::vector<std::string> _items;
        std::vector<int>         _numbers;

       public:
        ADDER(_count)
        INTERNAL_ADDER(_sum)
        ADDER(_text)
        ADDER(_items)
        INTERNAL_ADDER(_numbers)

        void addNumber(int v) { _add_numbers(v); }

        [[nodiscard]] const std::vector<std::string>& items() const
        {
            return _items;
        }
        [[nodiscard]] const std::vector<int>& numbers() const
        {
            return _numbers;
        }

        void addToSum(double v) { _add_sum(v); }

        [[nodiscard]] int         count() const { return _count; }
        [[nodiscard]] double      sum() const { return _sum; }
        [[nodiscard]] std::string text() const { return _text; }
    };
}   // namespace

TEST_CASE("ADDER adds to the member", "[utils][members]")
{
    Counter c;
    c.add_count(4);
    REQUIRE(c.count() == 5);
    c.addToSum(1.5);
    REQUIRE(c.sum() == 2.0);
    c.add_text("bc");
    REQUIRE(c.text() == "abc");
}

TEST_CASE("ADDER pushes back into a std::vector", "[utils][members]")
{
    Counter c;
    c.add_items("x");
    c.add_items(std::string{"y"});
    c.addNumber(3);
    c.addNumber(4);
    REQUIRE(c.items() == std::vector<std::string>{"x", "y"});
    REQUIRE(c.numbers() == std::vector<int>{3, 4});
}
