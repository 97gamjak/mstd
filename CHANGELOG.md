# Changelog

All notable changes to this project will be documented in this file.

## Next Release

### Feature

- add static Vector3d with mp-units support

<!-- insertion marker -->
## [1.12.0](https://github.com/repo/owner/releases/tag/1.12.0) - 2026-12-31

### Units

- move `rad` and `deg` to the `mp_units::angular` system so that angles are no longer dimensionless (issue #234)
- `mstd::detail` trig hooks now use `mp_units::angular::<fn>` for `angular::angle` quantities and fall back to `mp_units::si::<fn>` otherwise
- **breaking:** `mstd::units` no longer pulls in `mp_units::si::unit_symbols` via a using-directive; the unit symbols are now forwarded explicitly: `m`, `cm`, `mm`, `um`, `nm`, `pm`, `rad`, `deg`, `s`, `ms`, `us`, `ns`, `ps`, `fs`, `kg`, `g`, `kJ`, `J`, `eV`, `mol`, `Pa`, `Hz`, `K`

## [1.11.1](https://github.com/repo/owner/releases/tag/1.11.1) - 2026-12-29

### File

- add `mstd::FileStatus` enum (`Ok`, `NotFound`, `WrongType`, `NotAccessible`) in `mstd/file/file.hpp`
- **breaking:** replace `File::exists()` (returning `bool`) with `File::status()` returning a `FileStatus`, so callers can distinguish a missing path, a path of the wrong type and a path that cannot be accessed; `status()` never throws
- add `mstd::RegularFile` and `mstd::Directory`, thin `File` subclasses that fix the `FileType` in their constructor

### Tests

- rewrite the `mstd::File` tests for `status()` and add tests for `RegularFile` and `Directory`, including unreadable files and directories (skipped when running as root)

## [1.11.0](https://github.com/repo/owner/releases/tag/1.11.0) - 2026-12-29

### File

- add `mstd::FileType` enum (`RegularFile`, `Directory`) in `mstd/file/file.hpp`
- **breaking:** `mstd::File` constructor now takes a `FileType` as second argument; `File::exists()` checks for a regular file or a directory accordingly
- fix include guard check for `file_impl.hpp` in `file.hpp` (`__MSTD__FILE__FILE_IMPL_HPP__`), so the impl header is no longer included twice

### Tests

- add unit tests for `mstd::File` (`test/file`)

## [1.10.0](https://github.com/repo/owner/releases/tag/1.10.0) - 2026-12-26

### Utils

- add `INTERNAL_GETTER_INDEX` macro

## [1.9.0](https://github.com/repo/owner/releases/tag/1.9.0) - 2026-12-16

### Utils

- add `ADDER(name)` and `INTERNAL_ADDER(name)` macros in `mstd/utils/members.hpp`: generate `add##name(value)` / `_add##name(value)` member functions performing `name += value`
- `ADDER(name)` and `INTERNAL_ADDER(name)` now append via `name.push_back(value)` for containers without `operator+=` such as `std::vector`; the argument is then the element type
- add `mstd::detail::add_to` and `mstd::detail::adder_t` helpers in `mstd/shared/traits/getter.hpp`

## [1.8.0](https://github.com/repo/owner/releases/tag/1.8.0) - 2026-12-13

### Types

- `mstd::StrongType` with the `ORDERED` trait can now be compared directly with its underlying type `T` (`<=>` and `==`), in addition to comparison with another `StrongType` of the same kind
- `operator<=>` of `mstd::StrongType` is now user-provided instead of defaulted, comparing the underlying values
- mark `StrongType::toString()` as `[[nodiscard]]`

### Utils

- add `CONST_GETTER_FROM_PTR(name)` and `GETTER_FROM_PTR(name)` macros in `mstd/utils/members.hpp`: generate public `get##name()` accessors that dereference a pointer member (`*name`), const only or mutable together with const
- add `CONST_GETTER_INDEX_FROM_PTR(name, ...)` and `GETTER_INDEX_FROM_PTR(name, ...)` macros in `mstd/utils/members.hpp`: the indexed counterparts of the pointer getters, with the trailing arguments listing the allowed index types
- `GETTER_INDEX(name, ...)` now reuses `CONST_GETTER_INDEX(name, ...)` for its const accessor

## [1.7.0](https://github.com/repo/owner/releases/tag/1.7.0) - 2026-12-06

### Utils

- add `GETTER_INDEX(name, ...)` and `CONST_GETTER_INDEX(name, ...)` macros in `mstd/utils/members.hpp`: generate `get##name(index)` accessors returning `name[index]` (mutable and const, or const only); the trailing arguments list the allowed index types, which may be integers or strong index types exposing a `.get()` method, anything else is rejected at compile time
- add `mstd::detail::to_index` and `mstd::detail::index_allowed_v` helpers in `mstd/shared/traits/getter.hpp`

## [1.6.0](https://github.com/repo/owner/releases/tag/1.6.0) - 2026-12-04

### Utils

- add `MSTD_REF_GETTER(name)` and `INTERNAL_MSTD_REF_GETTER(name)` macros in `mstd/utils/members.hpp`: generate a non-const `get##name()` / `_get##name()` returning a mutable reference to the object an `mstd::Ref` member refers to (`name.get()`), together with the const accessor; a `static_assert` rejects an `mstd::ConstRef` (`Ref<const T>`) member for the non-const getter
- rename `CONST_MSTD_CONST_REF_GETTER(name)` to `CONST_MSTD_REF_GETTER(name)` and `INTERNAL_CONST_MSTD_CONST_REF_GETTER(name)` to `INTERNAL_CONST_MSTD_REF_GETTER(name)` in `mstd/utils/members.hpp`, as they work for every `mstd::Ref` member (also the non-const ones)

## [1.5.0](https://github.com/repo/owner/releases/tag/1.5.0) - 2026-11-26

### Utils

- add `CONST_MSTD_CONST_REF_GETTER(name)` and `INTERNAL_CONST_MSTD_CONST_REF_GETTER(name)` macros in `mstd/utils/members.hpp`: generate a const `get##name()` / `_get##name()` accessor for `mstd::ConstRef` members, returning a reference to the referenced object (`name.get()`)
- make the move constructor and move assignment operator generated by `MSTD_DEFAULT_MOVE(className)` in `mstd/utils/constructors.hpp` `noexcept`

## [1.4.0](https://github.com/repo/owner/releases/tag/1.4.0) - 2026-11-23

### Utils

- add `INTERNAL_GETTER(name)` macro in `mstd/utils/members.hpp`: generates both a non-const `_get##name()` returning a mutable reference and a const `_get##name() const` for protected/private scope
- add `IMPL_GETTER(impl, name)` and `IMPL_CONST_GETTER(impl, name)` macros in `mstd/utils/members.hpp`: generate `get##name()` accessors that forward to a member of an implementation object (`impl->name`), e.g. for pimpl-style classes
- add `GETTER_SETTER(name)` macro in `mstd/utils/members.hpp`: generates the mutable and const `get##name()` together with `set##name(value)`
- add `INTERNAL_CONST_GETTER_FROM_PTR(name)` and `INTERNAL_GETTER_FROM_PTR(name)` macros in `mstd/utils/members.hpp`: generate `_get##name()` accessors that dereference a pointer member (`*name`)

## [1.3.0](https://github.com/repo/owner/releases/tag/1.3.0) - 2026-11-22

### Types

- add `mstd::SemVer<HasPrefix>` (aliases `SemVerWithPrefix` / `SemVerWithoutPrefix`) and `mstd::SemVerBase` in `mstd/types/semver/semver.hpp`: a semantic version `[v]major.minor.patch[+hash]` that is fully usable in constant expressions (the optional hash, e.g. a git commit hash, is stored inline with a capacity of 64 characters)
  - `from_string(std::string_view)` parses strictly and throws `InvalidArgument` (a compile error in a constant expression) on malformed input such as a missing/unexpected `v` prefix, trailing characters, or an empty, too long or invalid hash
  - the hash never takes part in ordering: `==` compares base and hash, while `<=>` is a `std::partial_ordering` that is `unordered` for equal bases with different hashes; compare `base()` to order versions regardless of their hash
  - `to_string()`, `base()`, `hash()` and `has_hash()` accessors

## [1.2.0](https://github.com/repo/owner/releases/tag/1.2.0) - 2026-11-21

### Utils

- add `GETTER(name)` macro in `mstd/utils/members.hpp`: generates both a non-const `get##name()` returning a mutable reference and a const `get##name() const` (by value for small trivially copyable types, otherwise by const reference)

## [1.1.0](https://github.com/repo/owner/releases/tag/1.1.0) - 2026-11-20

### String

- add `mstd::split(str, delim)` and `mstd::split<T>(str, delim, transform)` in `mstd/string/split.hpp` as the counterpart of `mstd::join`

## [1.0.0](https://github.com/repo/owner/releases/tag/1.0.0) - 2026-11-20

### Math

- add `mstd::erfc(x)` for arithmetic types and dimensionless quantities (plain number result)

### Units

- add unit `amu` (1 amu = 1.66053906892e-27 kg)
- add unit `hartree` (1 Eh = 4.3597447222060e-18 J)

### Utils

- add helper macros in `mstd/utils/members.hpp`:
  - `CONST_GETTER_SETTER(name)`: generate `get##name()` and `set##name(value)` in one go
  - `STATIC_GETTER(name)` / `STATIC_SETTER(name)` / `STATIC_GETTER_SETTER(name)`: static variants of the getter and setter

## [0.16.0](https://github.com/repo/owner/releases/tag/0.16.0) - 2026-11-10

- add unit `bohr` (1a0 = 5.29177210544e-11 m)

## [0.15.0](https://github.com/repo/owner/releases/tag/0.15.0) - 2026-11-09

### Math

- add `mstd::abs(x)` and `mstd::fabs(x)` for arithmetic types and quantities (quantities always keep their quantity type)

### Units

- add unit `angstrom` (1 Å = 1e-10 m)
- add units `kcal` (thermochemical, 1 kcal = 4184 J) and `kcal_per_mol`

## [0.14.0](https://github.com/repo/owner/releases/tag/0.14.0) - 2026-11-08

### Math

- add `mstd::pow<Num, Den = 1>(x)`, `mstd::sqrt(x)` and `mstd::cbrt(x)`; dispatch to `std::` for arithmetic types and to `mp_units` for quantities (dimensioned quantities keep their quantity type, dimensionless ones return a plain number)
- add runtime-exponent overload `mstd::pow(base, exponent)` for arithmetic types and dimensionless quantities (returns a plain number)
- add `mstd::exp(x)` and `mstd::log(x)` for arithmetic types and dimensionless quantities (plain number result)
- add `mstd::max(a, b)` and `mstd::min(a, b)`: return the common type by value, so mixed arithmetic types and quantities with different units work; dimensionless quantities collapse to plain numbers
- move `mstd::detail::adl_tag` to `mstd/math/adl.hpp`

## [0.13.0](https://github.com/repo/owner/releases/tag/0.13.0) - 2026-11-08

### Utils

- add helper macros in `mstd/utils/constructors.hpp` to delete or default a class's special member functions:
  - `MSTD_NO_COPY(className)` / `MSTD_DEFAULT_COPY(className)`: delete / default the copy constructor and copy assignment
  - `MSTD_NO_MOVE(className)` / `MSTD_DEFAULT_MOVE(className)`: delete / default the move constructor and move assignment
  - `MSTD_DEFAULT_DESTRUCTORS(className)`: default the destructor
  - `MSTD_DEFAULT_CONSTRUCTORS(className)`: default copy, move and destructor
  - `MSTD_RAII_DEFAULT_MOVE(className)`: non-copyable, defaulted move
  - `MSTD_RAII_NO_MOVE(className)`: non-copyable, non-movable

## [0.12.1](https://github.com/repo/owner/releases/tag/0.12.1) - 2026-11-06

### Units

- add unit `per_Pa`

## [0.12.0](https://github.com/repo/owner/releases/tag/0.12.0) - 2026-11-05

### Units

- add unit tests for `mstd::units::bar` and the `mstd::units::per_cm`/`mstd::units::per_bar` inverse units

## [0.11.0](https://github.com/repo/owner/releases/tag/0.11.0) - 2026-11-02

### Types

- add `mstd::units::relaxation_time`, an `isq::duration`-based quantity spec for the SI system
- add `mstd::units::per_cm` unit alias (`one / cm`)

### Units

- add `mstd::toFreq`, converting a wave number quantity to its corresponding frequency in Hz using the speed of light in vacuum
- add `mstd::toWavenumber`, converting a frequency quantity to its corresponding wave number in cm⁻¹ using the speed of light in vacuum
- split `mstd::units`'s `using namespace`/alias declarations out of `mstd/units.hpp` into the new `mstd/units/namespace.hpp`, included and exported by `mstd/units.hpp` as before

## [0.10.0](https://github.com/repo/owner/releases/tag/0.10.0) - 2026-11-01

### Types

- add `mstd::Tag<N>`, a compile-time, trivially-copyable string wrapper that can be deduced from a string literal and used as a non-type template parameter, with `view()`/`to_string()` accessors

## [0.9.0](https://github.com/repo/owner/releases/tag/0.9.0) - 2026-10-23

### Breaking Changes

- replace the custom `mstd::Quantity`/`mstd::Dim`/`mstd::Unit` stack with a thin `mstd/units.hpp` facade over [mp-units](https://github.com/mpusz/mp-units); `mstd::quantity` is now an alias for `mp_units::quantity`, and all SI unit symbols are available via `using namespace mstd::units`
- simplify `mstd/type_traits/quantity_traits.hpp`: the old `UnitType`/`DimType`/`DimRatioType` concepts are removed and replaced by `mstd::QuantityLike`, `mstd::UnitLike`, and `mstd::NonArithmeticScalar` concepts that match the mp-units interface

### Math

- add `mstd/math/angular.hpp` (included by `mstd/math.hpp`) providing `mstd::sin`, `mstd::cos`, and `mstd::tan` that dispatch to `std::sin/cos/tan` for arithmetic types and to `mp_units::si::sin/cos/tan` for `mp_units::quantity` angular quantities via an ADL hook (`*_impl` + `mstd::detail::adl_tag`), so downstream code can call `mstd::sin(angle)` uniformly regardless of whether `angle` is a `double` or an `mp_units::quantity`

## [0.8.2](https://github.com/repo/owner/releases/tag/0.8.2) - 2026-10-18

### Utils

- rename `__CONST_GETTER__`/`__CONST_PROPERTY_GETTER__`/`__SETTER__`/`__PROPERTY_SETTER__` to `CONST_GETTER`/`CONST_PROPERTY_GETTER`/`SETTER`/`PROPERTY_SETTER`, and add `INTERNAL_CONST_GETTER`/`INTERNAL_CONST_PROPERTY_GETTER`/`INTERNAL_SETTER`/`INTERNAL_PROPERTY_SETTER` counterparts that generate `_name_()`/`_name_(value)` member functions instead of `name()`/`name(value)`, for exposing the same accessors under protected/private scope without colliding with the public name

## [0.8.1](https://github.com/repo/owner/releases/tag/0.8.1) - 2026-10-18

### Utils

- add `__SETTER__(name)`, a helper macro that generates a `constexpr`, conditionally `noexcept` setter member function assigning its by-value/by-reference `getter_t`-typed argument to the matching `_name` data member, for plain data members
- add `__PROPERTY_SETTER__(name)`, the `Property`/`CacheProperty` counterpart of `__SETTER__`, forwarding its argument to `_name.set(value)`
- add `__CONST_PROPERTY_GETTER__(name)`, a helper macro that generates a `const`, conditionally `noexcept` getter member function forwarding to `_name.get()`, for wrapping a `Property`/`CacheProperty` data member the same way `__CONST_GETTER__` wraps a plain one
- move the `pass_by_value_v`/`getter_value` helpers behind `__CONST_GETTER__` into `mstd::detail` in the new `mstd/shared/traits/getter.hpp`, and add `mstd::detail::getter_t<T>`, the type alias (`T` or `const T&`) matching `getter_value`'s by-value/by-reference choice

### Types

- change `mstd::Property<T>::get()` to return `mstd::detail::getter_t<T>` instead of always `const T&`, so small trivially-copyable `T` are now returned by value like `__CONST_GETTER__`-generated getters
- relax the `Source` concept's `get()` requirement from `std::same_as<const typename S::value_type&>` to `std::convertible_to<const typename S::value_type&>`, so sources (e.g. `Property`) that return their value by value for small types still satisfy it

## [0.8.0](https://github.com/repo/owner/releases/tag/0.8.0) - 2026-10-18

### Utils

- add `__CONST_GETTER__(name)`, a helper macro that generates a `const`, `noexcept` getter member function returning the matching `_name` data member, by value for small trivially-copyable types (`sizeof(T) <= 2 * sizeof(void*)`) or by `const&` otherwise, as decided by the new `getter_value`/`pass_by_value_v` helpers; the member function's return type is `decltype(auto)` so it actually reflects `getter_value`'s by-value/by-reference choice instead of forcing a `const&` return that would dangle for the by-value case

## [0.7.0](https://github.com/repo/owner/releases/tag/0.7.0) - 2026-10-16

### Types

- add `mstd::Cache<T, Sources...>`, a lazily-computed cache that recomputes its value only when a domain of one of its `Source` sources has advanced since the last computation; add `mstd::BoundCache<T, Sources...>`, a non-copyable, non-movable variant that binds its sources by address at construction and is itself a `Source`
- add `mstd::MemberCache<T, Owner, Members...>`, a cache that lives as a member of an owner class and names its sources as pointers to other data members of that owner (`Property`/`CacheProperty` or other `MemberCache`s), so the owner keeps its defaulted copy/move/assignment; add `mstd::SyncCache<T, Owner, Members...>`, its thread-safe counterpart, where concurrent `get()` calls recompute a stale value exactly once and a hit is lock-free
- add `mstd::GlobalEpoch<Domain>`, a static atomic epoch counter per domain used to detect when a cache's sources have advanced
- add `mstd::Property<T>` and `mstd::CacheProperty<T, Domain>`, the latter tracking a version/epoch of its value so dependent caches can detect changes
- add `mstd::Id<T, Tag>`, `mstd::Stamp<T>` (an `Id`/`Version` pair) and `mstd::Version` (a `StrongSizeT`), plus the `StrongSizeT<Tag>` alias of `StrongType` for ordered, hashable, incrementable, arithmetic size-based strong types

### Debugging

- add `MSTD_HOT_PATH`/`MSTD_HOT_PATH_STRICT` scope macros and `MSTD_ASSERT_NOT_HOT`/`MSTD_ASSERT_NOT_STRICT`, which throw `PerformanceError` when a write/recompute (or, in strict scopes, a cache hit) happens inside a marked hot path; compiled out entirely unless `MSTD_DEBUG` or `MSTD_PERF_CHECKS` is defined

### Error Handling

- add `mstd::BaseException<ExceptionType>` and the `ExceptionType` enum (currently `RuntimeError`) as the foundation for the library's typed exceptions, used by `PerformanceError`

## [0.6.0](https://github.com/repo/owner/releases/tag/0.6.0) - 2026-10-03

### Types

- add `mstd::Ref<T>`, a rebindable, non-null reference wrapper (and `mstd::ConstRef<T>` shorthand for `Ref<const T>`) intended to replace reference data members, which delete copy/move assignment; unlike `std::reference_wrapper` it provides `operator->`/`operator*`, cannot bind to rvalues, and converts implicitly from `Ref<U>` to `Ref<T>` wherever `U&` converts to `T&`

### Enum

- fix `operator&` on `MSTD_ENUM_BITFLAG` enums failing to compile under `-Werror` for some underlying types: the bitwise `&` of two `Underlying` operands promotes to `int`, which brace-initializing `EnumName##FlagTest` from directly triggered `-Werror=narrowing` for small underlying types (e.g. `uint8_t`); routing the result through a plain `Underlying result = ...;` first avoids that without triggering `-Werror=useless-cast` for `unsigned`-width underlying types

## [0.5.1](https://github.com/repo/owner/releases/tag/0.5.1) - 2026-10-03

### String

- relax `join` to accept any `std::ranges::input_range` instead of requiring the custom `joinable_range` concept, and switch the default element-to-string conversion from `std::string(s)` to `std::format("{}", s)`, so `join` now works on ranges of any formattable element type, not just string-like ones

## [0.5.0](https://github.com/repo/owner/releases/tag/0.5.0) - 2026-10-01

### Enum

- add `EnumName##Meta::aliasNames()`, returning just the alias texts registered in `EnumAliases` as a plain `std::array<std::string_view, N>`, for callers that don't need to know which enumerator each alias belongs to (use `aliases()` for that)
- add `EnumName##Meta::spellingNames()`, returning the text of every `spellings()` entry (original names, `EnumNames` overrides, and `EnumAliases` aliases together) as a plain `std::array<std::string_view, N>`, e.g. for building a "possible values are: ..." message; unlike `aliasNames()`, which only lists the extra alias spellings, this also includes the enum's own names

### String

- add an overload of `join` taking a `transform` function, letting each range element be converted to a string on the fly instead of requiring the range to already hold strings

## [0.4.0](https://github.com/repo/owner/releases/tag/0.4.0) - 2026-09-30

### Enum

- split `enum.hpp` into `enum/enum.hpp`, `enum/enum_bit_flags.hpp` (renamed from `enum_bit_flage.hpp`) and `enum/enum_string.hpp`, with `mstd/enum.hpp` now re-exporting all three
- move `EnumFromString`/`EnumToString` into namespace `mstd`, fixing a compile error in `from_string` which referenced `mstd::EnumFromString` on an undefined name
- add extensive unit test coverage for `MSTD_ENUM` and `MSTD_ENUM_BITFLAG`
- rename `EnumToString`/`EnumFromString` to `EnumNames`/`EnumAliases`, letting `EnumNames` override the generated spelling of individual enumerators (via `name()`/`toString()`) and `EnumAliases` register extra strings that `from_string`/`from_stringCaseInsensitive` accept, on top of the generated name; both are checked at compile time for case-insensitive clashes against each other and the generated names (`mstd::makeNames`/`mstd::makeAliases`)
- turn `EnumName##Meta::names` from a static array into a `names()` member function, so it reflects any `EnumNames` override; the untouched, macro-generated spellings remain available as `EnumName##Meta::originalNames`

## [0.3.0](https://github.com/repo/owner/releases/tag/0.3.0) - 2026-09-26

### File

- add new (very thin) type `File` for type safe string handling 

## [0.2.6](https://github.com/repo/owner/releases/tag/0.2.6) - 2026-09-23

### Enum

- add possiblity to use `from_stringCaseInsensitive` if the different enum values allow it (compile time checked)

## [0.2.5](https://github.com/repo/owner/releases/tag/0.2.5) - 2026-09-20

### Enum

- add operator~ and operator&=

## [0.2.4](https://github.com/repo/owner/releases/tag/0.2.4) - 2026-09-16

### Enum

- more clang-tidy fix for enum type

## [0.2.3](https://github.com/repo/owner/releases/tag/0.2.3) - 2026-08-26

### Types

- add `std::hash` function to strong type definition

## [0.2.2](https://github.com/repo/owner/releases/tag/0.2.2) - 2026-08-22

### Enum

- make mstd enum type clang-tidy conform

## [0.2.1](https://github.com/repo/owner/releases/tag/0.2.1) - 2026-08-19

### Types

- as for requires g++ needs static cast to bool for flagset - this bug has been fixed

## [0.2.0](https://github.com/repo/owner/releases/tag/0.2.0) - 2026-08-18

### Types

- add convenient template for creating strong types easily

### Type Traits

- Introduce new concept `HasToString`

## [0.1.5](https://github.com/repo/owner/releases/tag/0.1.5) - 2026-08-13

### Enum

- make enum.hpp clang-tidy compliant

## [0.1.4](https://github.com/repo/owner/releases/tag/0.1.4) - 2026-07-26

### Compilation

- Add version 14.0 as minimum requirement for the gcc compiler

### Feature

- add mp-units library
- add `operator|=` for bitflag enums

## [0.1.3](https://github.com/repo/owner/releases/tag/0.1.3) - 2026-06-13

### Enum

- add `EnumNameStr` as a member of EnumMeta

## [0.1.2](https://github.com/repo/owner/releases/tag/0.1.2) - 2026-05-07

### Enum

- define only forward declaration if MOC_RUN compilation is processing enum definition

## [0.1.1](https://github.com/repo/owner/releases/tag/0.1.1) - 2026-03-09

- Update test/CMakeLists.txt to implicitly take care of including the Catch2 submodule

### Type Traits

- Fix missing concept header in `arithmetic_traits.hpp`

## [0.1.0](https://github.com/repo/owner/releases/tag/0.1.0) - 2026-02-27

### Enum

- introduce `MSTD_ENUM_BITFLAG` for bitwise operations on enums

### String

- introduce new string library
- add `join` function to concatenate string_view like ranges with a delimiter

### Type Traits

- add concept `joinable_range`

## [0.0.3](https://github.com/repo/owner/releases/tag/0.0.3) - 2026-02-08

### CI

- Add devops python library first version for all kind of custom static code analysis
- Add `update_changelog` from devops package to create_tag CI
- Add hotfix branch release handling to auto increment version patch aka `major.minor.patch`

### Error Handling

- Add compile time warning macros for buggy libraries and buggy headers (used atm in quantity lib as long as it is not fixed)

### Compilation

- Add Compile flag `MSTD_IGNORE_BUGGY_CODE` to ignore any kind of warnings for buggy libraries or headers
- Add exhaustive error flags for compilation
- Add checking of doxygen comments via building docs (no docs is building for gh pages - yet)

### Cleanup

- Cleanup header guards to follow common rule with folder and file structure

### Enums

- Introduce type traits for mstd enums: `using EnumMeta = typename enum_meta<Enum>::type`
- Make `EnumMeta::index` return std::optional instead of -1 in case of error
- Add a `values_view` to `EnumMeta` returning a `std::span` for having a nicer API in special cases

## [0.0.2](https://github.com/97gamjak/mstd/releases/tag/0.0.2) - 2025-11-20

### New Feature

#### Physics

- lie potential with general M,N potential (documentation coming soon)
- Lennard Jones potential as specialization of lie potential (documentation coming soon)

#### Math

- `cpow` function for compile time power function with integer exponents 

#### Type Traits

- introducing new type_traits library
- introducing type traits for arithmetic operations, i.e. +,-,*,/
  
### Feature

#### Quantity

- This functionality is at the moment faulty - DO NOT USE IT

### Known Bugs

- full quantity library is not usable at the moment!

### Breaking Changes

- remove all `sub-namespaces` besides `mstd` and `details`  

## [0.0.1](https://github.com/97gamjak/mstd/releases/tag/0.0.1) - 2025-10-04

### Feature

- Introduce Quantity class for compile time unit conversions

### CI

- add CI to create automatically a tag and a release on github

### Bug Fix

- add permissions to create tag workflow















































