// SPDX-License-Identifier: GPL-3.0-only
// the control unit values the reader asks for: identifiers, width and scale of each, defaults for the N55 engine
#ifndef APPS_DPF_READER_TABLE_HPP
#define APPS_DPF_READER_TABLE_HPP
#include "apps/dpf/reader/wake.hpp"
#include "apps/dpf/record.hpp"

namespace dpf_reader {
// tyre, lamp, clutch and list replies have widths of their own to mark them, the other widths are 1, 2 and 4
enum { kTyreBytes = 10, kLampBytes = 9, kClutchBytes = 11, kListBytes = 12 };
// clutches B to E come in the reply for clutch A, so they are not asked for
const dpf::mask_t kFollowers = dpf::shift(dpf::mask_t(15), dpf::fill_b) |
                               dpf::shift(dpf::mask_t(15), dpf::rapid_b);
struct Spec {
    const char* name;
    unsigned did, width;  // a did of zero is not read
    bool is_signed;
    double mul, add;  // the metric is raw * mul + add
    int low, high;  // the plausible metrics
    unsigned spare[2];  // other identifiers of the same value, asked in turn when the unit refuses the one before

    unsigned choices() const { return !did ? 0 : 1 + (spare[0] != 0) + (spare[1] != 0); }
    unsigned choice(unsigned n) const { return n ? spare[n - 1] : did; }
};

struct Table {
    Spec at[dpf::metric_count];
    bool list;  // the engine pages' values are read through the unit's list under F302

    static unsigned tyres(unsigned did) { return (unsigned(kTyreEcu) << 24) | did; }
    static unsigned body(unsigned did) { return (unsigned(kBodyEcu) << 24) | did; }
    static unsigned gears(unsigned did) { return (unsigned(kGearEcu) << 24) | did; }

    Table() : list(true) {
        // the petrol N55 (MEVD172Y) has no particulate filter, so the filter's values are not read
        static const Spec defaults[dpf::metric_count] = {
            {"soot", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"ash", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"since_km", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"filter_temp", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"pressure_diff", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"interval_km", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"regen_count", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"interrupted", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"since_hours", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"soot_measured", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"soot_model", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"regen_wanted", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"regen_locked", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"catalyst_temp", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"regen_status", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            // engine: oil pressures in hundredths of a bar, oil level in millimetres
            {"rpm", 0x4807, 2, false, 0.25, 0, 0, 8000, {0, 0}},
            {"coolant", 0x4300, 1, false, 0.75, -48, -40, 200, {0, 0}},
            {"fuel_temp", 0x4AD5, 1, false, 0.75, -48, -40, 150, {0, 0}},
            {"oil_pressure", 0x4436, 2, false, 0.01, 0, 0, 120, {0, 0}},
            {"oil_target", 0x5862, 2, false, 0.01, 0, 0, 120, {0, 0}},
            {"oil_level", 0x4409, 1, false, 0.29296875, 0, 0, 200, {0, 0}},
            {"oil_temp", 0x4402, 2, false, 0.75, -48, -40, 200, {0, 0}},
            // turbo: absolute pressures in hPa
            {"boost", 0x4205, 2, false, 0.078125, 0, 0, 6000, {0, 0}},
            {"boost_target", 0x4AB0, 2, false, 0.0390625, 0, 0, 6000, {0, 0}},
            {"turbo_speed", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"air_mass", 0x5812, 2, false, 0.1, 0, 0, 2000, {0, 0}},
            {"intake_temp", 0x580F, 1, false, 0.75, -48, -40, 150, {0, 0}},
            {"charge_temp", 0x59D4, 2, false, 0.0234375, -273.15, -40, 250, {0, 0}},
            {"ambient", 0x4201, 2, false, 0.0390625, 0, 500, 1200, {0, 0}},
            // injection: fuel mass in tenths of a milligram, consumption in tenths of a litre an hour, rail
            // pressures in bar, lambda in hundredths and cylinder roughness in hundredths of 1/s²
            {"inj_quantity", 0x4522, 2, false, 0.2119478, 0, 0, 1500, {0, 0}},
            {"fuel_flow", 0x4ABF, 2, false, 0.0389105, 0, 0, 1000, {0, 0}},
            {"rail", 0x58EF, 2, false, 0.005, 0, 0, 3000, {0, 0}},
            {"rail_target", 0x4AC4, 2, false, 0.005, 0, 0, 3000, {0, 0}},
            {"lambda", 0x5889, 2, false, 0.024414, 0, 0, 300, {0, 0}},
            {"corr_1", 0x4A30, 2, true, 0.631593, 0, -2000, 2000, {0, 0}},
            {"corr_2", 0x4A31, 2, true, 0.631593, 0, -2000, 2000, {0, 0}},
            {"corr_3", 0x4A32, 2, true, 0.631593, 0, -2000, 2000, {0, 0}},
            {"corr_4", 0x4A33, 2, true, 0.631593, 0, -2000, 2000, {0, 0}},
            {"corr_5", 0x4A34, 2, true, 0.631593, 0, -2000, 2000, {0, 0}},
            {"corr_6", 0x4A35, 2, true, 0.631593, 0, -2000, 2000, {0, 0}},
            // battery: voltages in tenths of a volt
            {"voltage", 0x586A, 2, false, 0.0025, 60, 0, 200, {0, 0}},
            {"voltage_dde", 0x58CD, 1, false, 1, 0, 0, 200, {0, 0}},
            {"current", 0x5852, 2, false, 0.02, -200, -200, 1000, {0, 0}},
            {"battery_temp", 0x5854, 1, false, 0.75, -48, -40, 120, {0, 0}},
            {"alternator", 0x4604, 2, true, 0.125, 0, 0, 255, {0, 0}},
            {"outside_temp", 0x5817, 1, false, 0.75, -48, -50, 70, {0, 0}},
            {"battery_soc", 0x460F, 1, false, 0.390625, 0, 0, 100, {0, 0}},
            // the four wheel blocks of the tyre pressure unit, pressures in tenths of a bar
            {"tyre_1", tyres(0xDCD5), kTyreBytes, false, 1, 0, 0, 45, {0, 0}},
            {"tyre_2", tyres(0xDCD6), kTyreBytes, false, 1, 0, 0, 45, {0, 0}},
            {"tyre_3", tyres(0xDCD7), kTyreBytes, false, 1, 0, 0, 45, {0, 0}},
            {"tyre_4", tyres(0xDCD8), kTyreBytes, false, 1, 0, 0, 45, {0, 0}},
            // the gearbox: one reply holds clutches A to E, so only the line of clutch A is asked
            {"fill_a", gears(0x413A), kClutchBytes, true, 1, 0, -32768, 32767, {0, 0}},
            {"fill_b", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"fill_c", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"fill_d", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"fill_e", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"rapid_a", gears(0x4140), kClutchBytes, true, 1, 0, -32768, 32767, {0, 0}},
            {"rapid_b", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"rapid_c", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"rapid_d", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            {"rapid_e", 0, 0, false, 1, 0, 0, 0, {0, 0}},
            // gearbox oil temperature from the EGS, degrees Celsius: raw - 48
            {"gearbox_oil", gears(0xDA12), 2, false, 1, -48, -40, 150, {0, 0}},
            // the light and footwell unit: whether the front interior light is on
            {"cabin_light", body(0xD57C), kLampBytes, false, 1, 0, 0, 1, {0, 0}},
            // service 19: the value is the number of codes
            {"faults", kReadFaults, 0, false, 1, 0, 0, 10000, {0, 0}},
            // Stage 2+: target lambda, lambda control and adaptation in percent, low fuel in hundredths of a bar,
            // ignition in degrees and speed in km/h
            {"lambda_target", 0x5816, 2, false, 0.024414, 0, 0, 300, {0, 0}},
            {"lambda_correction", 0x5806, 2, false, 0.30517578125, -100, -100, 100, {0, 0}},
            {"lambda_adaptation", 0x5807, 2, false, 0.30517578125, -100, -100, 100, {0, 0}},
            {"low_fuel", 0x58F3, 2, false, 0.1, 0, 0, 1200, {0, 0}},
            {"ignition", 0x59FA, 1, true, 0.75, 0, -100, 100, {0, 0}},
            {"speed", 0x4AB1, 2, false, 0.0078125, 0, 0, 400, {0, 0}}
        };
        for (unsigned i = 0; i < dpf::metric_count; ++i) at[i] = defaults[i];
    }

    // the value an identifier belongs to, for the log
    const char* label(unsigned did) const {
        for (unsigned i = 0; i < dpf::metric_count; ++i)
            for (unsigned n = 0; n < at[i].choices(); ++n)
                if (at[i].choice(n) == did) return at[i].name;
        return "";
    }

    dpf::mask_t readable() const {
    dpf::mask_t mask;
        for (unsigned i = 0; i < dpf::metric_count; ++i)
            if (at[i].did) mask |= dpf::bit(i);
        return mask;
    }
};
}
#endif
