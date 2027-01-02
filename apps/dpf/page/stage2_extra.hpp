// SPDX-License-Identifier: GPL-3.0-only
// the Stage 2+ fuel, ignition, temperature and context screens
#ifndef APPS_DPF_PAGE_STAGE2_EXTRA_HPP
#define APPS_DPF_PAGE_STAGE2_EXTRA_HPP
#include "apps/dpf/page/stage2_main.hpp"

namespace dpf_page {
// Stage 2+ fuel and ignition: target lambda, low fuel pressure, ignition and the two lambda corrections
inline void stage2_fuel_screen(unsigned* ids, const Values& v) {
    Stage2State state;
    const int low = v.value(dpf::low_fuel);
    state = low >= 400 ? stage2_good : low >= 350 ? stage2_warn : stage2_bad;
    const bool hasLow = v.has(dpf::low_fuel);
    stage2_show(ids, stage2_fuel, 0, stage2_number((low + 5) / 10, 1), hasLow, hasLow ? state : stage2_neutral);
    state = v.value(dpf::fuel_temp) <= 55 ? stage2_good :
            v.value(dpf::fuel_temp) <= 70 ? stage2_warn : stage2_bad;
    stage2_metric(ids, stage2_fuel, 1, v, dpf::fuel_temp, 0, state);
    stage2_metric(ids, stage2_fuel, 2, v, dpf::lambda_target, 2, stage2_neutral);
    stage2_metric(ids, stage2_fuel, 3, v, dpf::ignition, 0, stage2_neutral);
    state = stage2_level(stage2_abs(v.value(dpf::lambda_correction)), 5, 10);
    stage2_metric(ids, stage2_fuel, 4, v, dpf::lambda_correction, 0, state);
    state = stage2_level(stage2_abs(v.value(dpf::lambda_adaptation)), 5, 10);
    stage2_metric(ids, stage2_fuel, 5, v, dpf::lambda_adaptation, 0, state);
}

// temperatures, battery, oil pressure against its target
inline void stage2_thermal_screen(unsigned* ids, const Values& v) {
    Stage2State state;
    const int oil = v.value(dpf::gearbox_oil);
    state = oil > 120 ? stage2_bad : oil >= 40 && oil <= 110 ? stage2_good : stage2_warn;
    stage2_metric(ids, stage2_thermal, 0, v, dpf::gearbox_oil, 0, state);
    const int coolant = v.value(dpf::coolant);
    state = coolant > 117 ? stage2_bad : coolant >= 75 && coolant <= 110 ? stage2_good : stage2_warn;
    stage2_metric(ids, stage2_thermal, 1, v, dpf::coolant, 0, state);
    const int volts = v.value(dpf::voltage);
    state = volts >= 130 && volts <= 148 ? stage2_good : volts >= 120 && volts <= 155 ? stage2_warn : stage2_bad;
    stage2_metric(ids, stage2_thermal, 2, v, dpf::voltage, 1, state);
    state = v.value(dpf::charge_temp) <= 60 ? stage2_good :
            v.value(dpf::charge_temp) <= 65 ? stage2_warn : stage2_bad;
    stage2_metric(ids, stage2_thermal, 3, v, dpf::charge_temp, 0, state);
    const int battery = v.value(dpf::battery_temp);
    state = battery >= 0 && battery <= 50 ? stage2_good :
            battery >= -10 && battery <= 60 ? stage2_warn : stage2_bad;
    stage2_metric(ids, stage2_thermal, 4, v, dpf::battery_temp, 0, state);
    const bool hasTarget = v.has(dpf::oil_target) && v.value(dpf::oil_target) > 0;
    state = hasTarget ? stage2_level(stage2_abs(v.value(dpf::oil_pressure) - v.value(dpf::oil_target)), 25, 50)
                      : stage2_neutral;
    stage2_metric(ids, stage2_thermal, 5, v, dpf::oil_pressure, 2, state);
}

// engine context and consumption: these are readings to compare, not limits with a colour
inline void stage2_context_screen(unsigned* ids, const Values& v) {
    stage2_metric(ids, stage2_context, 0, v, dpf::speed, 0, stage2_neutral);
    stage2_metric(ids, stage2_context, 1, v, dpf::outside_temp, 0, stage2_neutral);
    stage2_metric(ids, stage2_context, 2, v, dpf::rpm, 0, stage2_neutral);
    stage2_metric(ids, stage2_context, 3, v, dpf::oil_level, 0, stage2_neutral);
    stage2_metric(ids, stage2_context, 4, v, dpf::air_mass, 0, stage2_neutral);
    stage2_metric(ids, stage2_context, 5, v, dpf::fuel_flow, 1, stage2_neutral);
}

inline void stage2_extra_values(unsigned* ids, const Values& v, unsigned screen) {
    if (screen == stage2_fuel) stage2_fuel_screen(ids, v);
    else if (screen == stage2_thermal) stage2_thermal_screen(ids, v);
    else if (screen == stage2_context) stage2_context_screen(ids, v);
}
}
#endif
