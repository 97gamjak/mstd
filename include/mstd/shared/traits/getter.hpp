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

#ifndef __MSTD__SHARED__TRAITS__GETTER_HPP__
#define __MSTD__SHARED__TRAITS__GETTER_HPP__

#include <cstddef>
#include <type_traits>

namespace mstd::detail
{
    /**
     * Determines if a type should be passed by value.
     */
    template <typename T>
    inline constexpr bool pass_by_value_v =
        std::is_trivially_copyable_v<T> && sizeof(T) <= 2 * sizeof(void *);

    /**
     * Returns the value of a member, either by value or by const reference,
     * depending on the type.
     */
    template <typename T>
    [[nodiscard]] constexpr decltype(auto) getter_value(const T &v) noexcept
    {
        if constexpr (pass_by_value_v<T>)
            return T{v};   // returns T (by value)
        else
            return (v);   // returns const T&
    }

    /**
     * Converts an index argument to std::size_t. Accepts anything implicitly
     * convertible to std::size_t (integers) or strong index types exposing
     * a .get() method returning such a value.
     */
    template <typename Index>
    [[nodiscard]] constexpr std::size_t to_index(const Index &index) noexcept
    {
        if constexpr (requires { index.get(); })
            return static_cast<std::size_t>(index.get());
        else
            return static_cast<std::size_t>(index);
    }

    /**
     * True if Index is one of the Allowed types. Integral types are
     * interchangeable (so a literal 0 is accepted where std::size_t is
     * allowed); every other type has to match exactly (ignoring cv/ref).
     */
    template <typename Index, typename... Allowed>
    inline constexpr bool index_allowed_v =
        ((std::is_same_v<std::remove_cvref_t<Index>, Allowed> ||
          (std::is_integral_v<std::remove_cvref_t<Index>> &&
           std::is_integral_v<Allowed>) ) ||
         ...);

    template <typename T>
    using getter_t =
        std::conditional_t<detail::pass_by_value_v<T>, T, const T &>;

    /**
     * True if a value of type T can be added to a T via operator+=
     * (arithmetic types, std::string, ...).
     */
    template <typename T>
    concept plus_assignable = requires(T &t, const T &v) { t += v; };

    /**
     * True if T is a container to which elements are added via push_back
     * (e.g. std::vector) and which is not plus_assignable.
     */
    template <typename T>
    concept push_back_addable =
        !plus_assignable<T> && requires(T &t, const typename T::value_type &v) {
            t.push_back(v);
        };

    /**
     * Type of the argument of an adder: T itself for plus_assignable types,
     * the element type for push_back containers.
     */
    template <typename T>
    struct adder_arg
    {
        using type = T;
    };

    template <push_back_addable T>
    struct adder_arg<T>
    {
        using type = typename T::value_type;
    };

    template <typename T>
    using adder_t = getter_t<typename adder_arg<T>::type>;

    /**
     * Adds a value to a member: member += value, or member.push_back(value)
     * for containers such as std::vector.
     */
    template <typename T, typename V>
    constexpr void add_to(T &member, const V &value) noexcept(
        noexcept(member += value)
    )
    requires plus_assignable<T>
    {
        member += value;
    }

    template <push_back_addable T, typename V>
    constexpr void add_to(T &member, const V &value)
    {
        member.push_back(value);
    }
}   // namespace mstd::detail

#endif   // __MSTD__SHARED__TRAITS__GETTER_HPP__
