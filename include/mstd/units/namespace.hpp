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

#ifndef __MSTD__UNITS__NAMESPACE_HPP__
#define __MSTD__UNITS__NAMESPACE_HPP__

#include <mp-units/systems/angular/units.h>
#include <mp-units/systems/isq/base_quantities.h>
#include <mp-units/systems/isq/electromagnetism.h>
#include <mp-units/systems/isq/mechanics.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/constants.h>

namespace mstd::units
{
    using namespace mp_units;
    using namespace mp_units::si;

    inline constexpr auto pressure        = mp_units::isq::pressure;
    inline constexpr auto compressibility = mp_units::isq::compressibility;
    inline constexpr auto mass            = mp_units::isq::mass;
    inline constexpr auto length          = mp_units::isq::length;
    inline constexpr auto volume          = mp_units::isq::volume;
    inline constexpr auto time            = mp_units::isq::time;
    inline constexpr auto distance        = mp_units::isq::distance;
    inline constexpr auto frequency       = mp_units::isq::frequency;
    inline constexpr auto wavenumber      = mp_units::isq::wavenumber;
    inline constexpr auto electric_charge = mp_units::isq::electric_charge;
    inline constexpr auto temperature =
        mp_units::isq::thermodynamic_temperature;

    // units that should be forwarded
    inline constexpr auto m  = mp_units::si::unit_symbols::m;
    inline constexpr auto cm = mp_units::si::unit_symbols::cm;
    inline constexpr auto mm = mp_units::si::unit_symbols::mm;
    inline constexpr auto um = mp_units::si::unit_symbols::um;
    inline constexpr auto nm = mp_units::si::unit_symbols::nm;
    inline constexpr auto pm = mp_units::si::unit_symbols::pm;

    inline constexpr auto rad = mp_units::angular::unit_symbols::rad;
    inline constexpr auto deg = mp_units::angular::unit_symbols::deg;

    inline constexpr auto s  = mp_units::si::unit_symbols::s;
    inline constexpr auto ms = mp_units::si::unit_symbols::ms;
    inline constexpr auto us = mp_units::si::unit_symbols::us;
    inline constexpr auto ns = mp_units::si::unit_symbols::ns;
    inline constexpr auto ps = mp_units::si::unit_symbols::ps;
    inline constexpr auto fs = mp_units::si::unit_symbols::fs;

    inline constexpr auto kg = mp_units::si::unit_symbols::kg;
    inline constexpr auto g  = mp_units::si::unit_symbols::g;

    inline constexpr auto kJ = mp_units::si::unit_symbols::kJ;
    inline constexpr auto J  = mp_units::si::unit_symbols::J;
    inline constexpr auto eV = mp_units::si::unit_symbols::eV;

    inline constexpr auto mol = mp_units::si::unit_symbols::mol;

    inline constexpr auto Pa = mp_units::si::unit_symbols::Pa;
    inline constexpr auto Hz = mp_units::si::unit_symbols::Hz;
    inline constexpr auto K  = mp_units::si::unit_symbols::K;

}   // namespace mstd::units

namespace mstd
{
    using mp_units::quantity;

}   // namespace mstd

#endif   // __MSTD__UNITS__NAMESPACE_HPP__
