// SPDX-License-Identifier: GPL-3.0-only
// the table for the filter, identifier choice and wake tests, with diesel filters and N55 injection readings
#ifndef APPS_DPF_READER_TEST_DIESEL_HOST_HPP
#define APPS_DPF_READER_TEST_DIESEL_HOST_HPP
#include "apps/dpf/reader/test_session_host.hpp"

namespace session_test {
inline void diesel_spec(Table& t, unsigned metric, unsigned did, unsigned width, double mul, double add, int low,
                        int high, unsigned spare = 0) {
    Spec& s = t.at[metric];
    s.did = did;
    s.width = width;
    s.is_signed = false;
    s.mul = mul;
    s.add = add;
    s.low = low;
    s.high = high;
    s.spare[0] = spare;
    s.spare[1] = 0;
}

inline void diesel_injection(Table& t) {
    diesel_spec(t, dpf::inj_quantity, 0x45D4, 2, 0.030517578, -1000, -100, 1500);
    diesel_spec(t, dpf::fuel_flow, 0x4ABF, 2, 0.0389105, 0, 0, 1000);
    diesel_spec(t, dpf::rail, 0x4748, 2, 0.04577707, 0, 0, 3000);
    diesel_spec(t, dpf::rail_target, 0x4715, 2, 0.04577707, 0, 0, 3000);
    diesel_spec(t, dpf::lambda, 0x5889, 2, 0.024414, 0, 0, 300);
    diesel_spec(t, dpf::corr_1, 0x5591, 2, 0.30517578, -10000, -2000, 2000);
    diesel_spec(t, dpf::corr_2, 0x5592, 2, 0.30517578, -10000, -2000, 2000);
    diesel_spec(t, dpf::corr_3, 0x5593, 2, 0.30517578, -10000, -2000, 2000);
    diesel_spec(t, dpf::corr_4, 0x5594, 2, 0.30517578, -10000, -2000, 2000);
    diesel_spec(t, dpf::corr_5, 0x5595, 2, 0.30517578, -10000, -2000, 2000);
    diesel_spec(t, dpf::corr_6, 0x5596, 2, 0.30517578, -10000, -2000, 2000);
}

inline Table diesel(bool list = false) {
    Table t;
    t.list = list;
    diesel_spec(t, dpf::soot, 0x44BE, 2, 0.15259, 0, 0, 2000, 0x03EA);
    diesel_spec(t, dpf::ash, 0x44BD, 2, 0.15259, 0, 0, 2000, 0x03E9);
    diesel_spec(t, dpf::since_km, 0x44BF, 4, 0.001, 0, 0, 999999, 0x03EB);
    diesel_spec(t, dpf::filter_temp, 0x44EF, 2, 0.031281, -50, -40, 1200, 0x041B);
    diesel_spec(t, dpf::pressure_diff, 0x44F8, 2, 0.045777, -1000, -200, 1500, 0x0424);
    diesel_spec(t, dpf::interval_km, 0x44C7, 2, 1, 0, 0, 65535, 0x03F3);
    diesel_spec(t, dpf::regen_count, 0x44B8, 2, 1, 0, 0, 65535, 0x0407);
    diesel_spec(t, dpf::interrupted, 0x44C0, 2, 1, 0, 0, 65535, 0x03EC);
    diesel_spec(t, dpf::since_hours, 0x44B7, 4, 0.0027778, 0, 0, 99999, 0x0408);
    diesel_spec(t, dpf::since_fuel, 0x44BC, 2, 0.1, 0, 0, 9999, 0x03E8);
    diesel_spec(t, dpf::soot_measured, 0x44B9, 2, 0.1, 0, 0, 2000, 0x0405);
    diesel_spec(t, dpf::soot_model, 0x44C1, 2, 0.1, 0, 0, 2000, 0x03ED);
    diesel_spec(t, dpf::regen_wanted, 0x44BB, 1, 1, 0, 0, 255, 0x0404);
    diesel_spec(t, dpf::regen_locked, 0x44C2, 1, 1, 0, 0, 255, 0x03EE);
    diesel_spec(t, dpf::catalyst_temp, 0x44F2, 2, 0.031281, -50, -40, 1200, 0x041E);
    diesel_spec(t, dpf::regen_status, 0x5372, 1, 1, 0, 0, 255);
    diesel_spec(t, dpf::rpm, 0x427F, 2, 0.09155413, 0, 0, 8000);
    diesel_spec(t, dpf::coolant, 0x461B, 2, 0.01, -100, -40, 200);
    diesel_spec(t, dpf::fuel_temp, 0x4459, 2, 0.01, -50, -40, 150);
    diesel_spec(t, dpf::oil_pressure, 0x42BC, 2, 0.01, 0, 0, 120);
    diesel_spec(t, dpf::oil_target, 0x42BA, 2, 0.01, 0, 0, 120);
    diesel_spec(t, dpf::oil_level, 0x452B, 2, 0.29296875, 0, 0, 200);
    diesel_spec(t, dpf::oil_temp, 0x4517, 2, 0.01, -100, -40, 200);
    diesel_spec(t, dpf::boost, 0x4841, 2, 0.15259022, 0, 0, 6000);
    diesel_spec(t, dpf::boost_target, 0x42C8, 2, 0.09155413, 0, 0, 6000);
    diesel_spec(t, dpf::turbo_speed, 0x4D67, 2, 0.003814755, 0, 0, 300);
    diesel_spec(t, dpf::air_mass, 0x47DC, 2, 0.1, 0, 0, 2000);
    diesel_spec(t, dpf::intake_temp, 0x4846, 2, 0.1, -273.14, -40, 150);
    diesel_spec(t, dpf::charge_temp, 0x4843, 2, 0.01, -100, -40, 250);
    diesel_spec(t, dpf::ambient, 0x4CF0, 2, 0.03051804, 0, 500, 1200);
    diesel_injection(t);
    diesel_spec(t, dpf::voltage, 0x428D, 2, 0.0025, 60, 0, 200);
    diesel_spec(t, dpf::voltage_dde, 0x4200, 2, 0.00389105, 0, 0, 200);
    diesel_spec(t, dpf::current, 0x4286, 2, 0.08, -200, -200, 1000);
    diesel_spec(t, dpf::battery_temp, 0x428C, 2, 0.00923705, -50, -40, 120);
    diesel_spec(t, dpf::alternator, 0x4290, 1, 1, 0, 0, 255);
    diesel_spec(t, dpf::outside_temp, 0x50A6, 2, 0.1, -273.14, -50, 70);
    diesel_spec(t, dpf::battery_soc, 0x43C2, 1, 1, -127, 0, 100);
    return t;
}
}
#endif
