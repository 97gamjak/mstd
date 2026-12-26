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

#ifndef __MSTD__UTILS__MEMBERS_HPP__
#define __MSTD__UTILS__MEMBERS_HPP__

#include "mstd/shared/traits/getter.hpp"   // IWYU pragma: keep -- for mstd::detail::getter_value

#define MSTD_DETAIL_GETTER(fn, name) \
    [[nodiscard]] constexpr auto& fn() noexcept { return name; }

#define MSTD_DETAIL_CONST_GETTER(fn, name)                     \
    [[nodiscard]] constexpr decltype(auto) fn() const noexcept \
    {                                                          \
        return ::mstd::detail::getter_value(name);             \
    }

#define MSTD_DETAIL_CONST_PROPERTY_GETTER(fn, name)                        \
    [[nodiscard]] decltype(auto) fn() const noexcept(noexcept(name.get())) \
    {                                                                      \
        return name.get();                                                 \
    }

#define MSTD_DETAIL_SETTER(fn, name)                                        \
    constexpr void fn(                                                      \
        ::mstd::detail::getter_t<std::remove_cvref_t<decltype(name)>> value \
    ) noexcept(std::                                                        \
                   is_nothrow_copy_assignable_v<                            \
                       std::remove_cvref_t<decltype(name)>>)                \
    {                                                                       \
        name = value;                                                       \
    }

// name += value, or name.push_back(value) for containers like std::vector
#define MSTD_DETAIL_ADDER(fn, name)                                        \
    constexpr void fn(                                                     \
        ::mstd::detail::adder_t<std::remove_cvref_t<decltype(name)>> value \
    ) noexcept(noexcept(::mstd::detail::add_to(name, value)))              \
    {                                                                      \
        ::mstd::detail::add_to(name, value);                               \
    }

#define MSTD_DETAIL_PROPERTY_SETTER(fn, name)                               \
    void fn(                                                                \
        ::mstd::detail::getter_t<                                           \
            typename std::remove_cvref_t<decltype(name)>::value_type> value \
    )                                                                       \
    {                                                                       \
        name.set(value);                                                    \
    }

#define MSTD_DETAIL_STATIC_GETTER(fn, name)                     \
    [[nodiscard]] static constexpr decltype(auto) fn() noexcept \
    {                                                           \
        return ::mstd::detail::getter_value(name);              \
    }

#define MSTD_DETAIL_STATIC_SETTER(fn, name)                                 \
    static constexpr void fn(                                               \
        ::mstd::detail::getter_t<std::remove_cvref_t<decltype(name)>> value \
    ) noexcept(std::                                                        \
                   is_nothrow_copy_assignable_v<                            \
                       std::remove_cvref_t<decltype(name)>>)                \
    {                                                                       \
        name = value;                                                       \
    }

#define MSTD_DETAIL_IMPL_CONST_GETTER(impl, fn, name)          \
    [[nodiscard]] constexpr decltype(auto) fn() const noexcept \
    {                                                          \
        return impl->name;                                     \
    }

#define MSTD_DETAIL_IMPL_GETTER(impl, fn, name) \
    [[nodiscard]] constexpr auto& fn() noexcept { return impl->name; }

#define MSTD_DETAIL_MSTD_REF_CONST_GETTER(fn, name) \
    [[nodiscard]] constexpr auto& fn() const noexcept { return name.get(); }

#define MSTD_DETAIL_MSTD_REF_GETTER(fn, name)                               \
    [[nodiscard]] constexpr auto& fn() noexcept                             \
    {                                                                       \
        /* non-const getter: refuse an mstd::ConstRef (Ref<const T>) */     \
        static_assert(                                                      \
            !std::is_const_v<                                               \
                typename std::remove_cvref_t<decltype(name)>::type>,        \
            "Non-const getter requires an mstd::Ref, not an mstd::ConstRef" \
        );                                                                  \
        return name.get();                                                  \
    }

// the trailing arguments (...) list the allowed index types
#define MSTD_DETAIL_CONST_GETTER_INDEX(fn, name, ...)                 \
    template <typename MstdIndex>                                     \
    requires(::mstd::detail::index_allowed_v<MstdIndex, __VA_ARGS__>) \
    [[nodiscard]] constexpr decltype(auto) fn(const MstdIndex& index) \
        const noexcept                                                \
    {                                                                 \
        return ::mstd::detail::getter_value(                          \
            name[::mstd::detail::to_index(index)]                     \
        );                                                            \
    }

#define MSTD_DETAIL_GETTER_INDEX(fn, name, ...)                       \
    template <typename MstdIndex>                                     \
    requires(::mstd::detail::index_allowed_v<MstdIndex, __VA_ARGS__>) \
    [[nodiscard]] constexpr auto& fn(const MstdIndex& index) noexcept \
    {                                                                 \
        return name[::mstd::detail::to_index(index)];                 \
    }

#define MSTD_DETAIL_CONST_GETTER_INDEX_FROM_PTR(fn, name, ...)        \
    template <typename MstdIndex>                                     \
    requires(::mstd::detail::index_allowed_v<MstdIndex, __VA_ARGS__>) \
    [[nodiscard]] constexpr decltype(auto) fn(const MstdIndex& index) \
        const noexcept                                                \
    {                                                                 \
        return *::mstd::detail::getter_value(                         \
            name[::mstd::detail::to_index(index)]                     \
        );                                                            \
    }

#define MSTD_DETAIL_GETTER_INDEX_FROM_PTR(fn, name, ...)              \
    template <typename MstdIndex>                                     \
    requires(::mstd::detail::index_allowed_v<MstdIndex, __VA_ARGS__>) \
    [[nodiscard]] constexpr auto& fn(const MstdIndex& index) noexcept \
    {                                                                 \
        return *(name[::mstd::detail::to_index(index)]);              \
    }

// ---- public scope: name() / name(value) ----

#define CONST_GETTER(name) MSTD_DETAIL_CONST_GETTER(get##name, name)
#define GETTER(name)       MSTD_DETAIL_GETTER(get##name, name) CONST_GETTER(name)
#define SETTER(name)       MSTD_DETAIL_SETTER(set##name, name)
#define CONST_GETTER_SETTER(name)             \
    MSTD_DETAIL_CONST_GETTER(get##name, name) \
    MSTD_DETAIL_SETTER(set##name, name)
#define GETTER_SETTER(name) \
    GETTER(name)            \
    SETTER(name)
#define CONST_GETTER_FROM_PTR(name) MSTD_DETAIL_CONST_GETTER(get##name, *name)
#define GETTER_FROM_PTR(name)            \
    MSTD_DETAIL_GETTER(get##name, *name) \
    CONST_GETTER_FROM_PTR(name)

// ---- public scope: add##name(value) -> name += value ----
// for std::vector (and similar containers without +=) the value is appended
// via name.push_back(value)

#define ADDER(name) MSTD_DETAIL_ADDER(add##name, name)

// ---- internal scope: _add##name(value) -> name += value ----

#define INTERNAL_ADDER(name) MSTD_DETAIL_ADDER(_add##name, name)

// ---- internal scope: _get##name() / _get##name() from pointer
// ----

#define INTERNAL_CONST_GETTER_FROM_PTR(name) \
    MSTD_DETAIL_CONST_GETTER(_get##name, *name)
#define INTERNAL_GETTER_FROM_PTR(name)    \
    MSTD_DETAIL_GETTER(_get##name, *name) \
    INTERNAL_CONST_GETTER(name)

// ---- public scope: get##name() / set##name(value) ----

#define CONST_PROPERTY_GETTER(name) \
    MSTD_DETAIL_CONST_PROPERTY_GETTER(get##name, name)
#define PROPERTY_SETTER(name) MSTD_DETAIL_PROPERTY_SETTER(set##name, name)

// ---- public scope: get##name() returning a (const) reference to
// name.get()
// ----

#define CONST_MSTD_REF_GETTER(name) \
    MSTD_DETAIL_MSTD_REF_CONST_GETTER(get##name, name)
#define MSTD_REF_GETTER(name)                    \
    MSTD_DETAIL_MSTD_REF_GETTER(get##name, name) \
    CONST_MSTD_REF_GETTER(name)
#define INTERNAL_CONST_MSTD_REF_GETTER(name) \
    MSTD_DETAIL_MSTD_REF_CONST_GETTER(_get##name, name)
#define INTERNAL_MSTD_REF_GETTER(name)            \
    MSTD_DETAIL_MSTD_REF_GETTER(_get##name, name) \
    INTERNAL_CONST_MSTD_REF_GETTER(name)

// ---- public scope: static get##name() / static set##name(value)
// ----

#define STATIC_GETTER(name) MSTD_DETAIL_STATIC_GETTER(get##name, name)
#define STATIC_SETTER(name) MSTD_DETAIL_STATIC_SETTER(set##name, name)
#define STATIC_GETTER_SETTER(name) \
    STATIC_GETTER(name)            \
    STATIC_SETTER(name)

// ---- implementation scope: impl->name() / impl->name(value) ----

#define IMPL_CONST_GETTER(impl, name) \
    MSTD_DETAIL_IMPL_CONST_GETTER(impl, get##name, name)
#define IMPL_GETTER(impl, name)                    \
    MSTD_DETAIL_IMPL_GETTER(impl, get##name, name) \
    IMPL_CONST_GETTER(impl, name)

// ---- protected / private scope: _name_() / _name_(value) ----

#define INTERNAL_CONST_GETTER(name) MSTD_DETAIL_CONST_GETTER(_get##name, name)
#define INTERNAL_GETTER(name) \
    MSTD_DETAIL_GETTER(_get##name, name) INTERNAL_CONST_GETTER(name)
#define INTERNAL_SETTER(name) MSTD_DETAIL_SETTER(_set##name, name)

// ---- protected / private scope: _get##name() / _set##name(value)
// ----

#define INTERNAL_CONST_PROPERTY_GETTER(name) \
    MSTD_DETAIL_CONST_PROPERTY_GETTER(_get##name, name)
#define INTERNAL_PROPERTY_SETTER(name) \
    MSTD_DETAIL_PROPERTY_SETTER(_set##name, name)

// ---- public scope: get##name(index) -> name[index] ----
// index may be an integer or a type with a .get() method (strong index)
// usage: GETTER_INDEX(_member, std::size_t, AtomIndex) -- the trailing
// arguments are the allowed index types
#define CONST_GETTER_INDEX(name, ...) \
    MSTD_DETAIL_CONST_GETTER_INDEX(get##name, name, __VA_ARGS__)
#define GETTER_INDEX(name, ...)                            \
    MSTD_DETAIL_GETTER_INDEX(get##name, name, __VA_ARGS__) \
    CONST_GETTER_INDEX(name, __VA_ARGS__)
#define CONST_GETTER_INDEX_FROM_PTR(name, ...) \
    MSTD_DETAIL_CONST_GETTER_INDEX(get##name, *name, __VA_ARGS__)
#define GETTER_INDEX_FROM_PTR(name, ...) \
    MSTD_DETAIL_GETTER_INDEX_FROM_PTR(get##name, name, __VA_ARGS__)
#define INTERNAL_GETTER_INDEX(name, ...)                    \
    MSTD_DETAIL_GETTER_INDEX(_get##name, name, __VA_ARGS__) \
    MSTD_DETAIL_CONST_GETTER_INDEX(_get##name, name, __VA_ARGS__)

#endif   // __MSTD__UTILS__MEMBERS_HPP__
