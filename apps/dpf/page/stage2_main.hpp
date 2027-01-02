// SPDX-License-Identifier: GPL-3.0-only
// the Stage 2 summary screen: boost, lambda, rail pressure, temperatures and cylinder roughness
#ifndef APPS_DPF_PAGE_STAGE2_MAIN_HPP
#define APPS_DPF_PAGE_STAGE2_MAIN_HPP
#include "apps/dpf/page/stage2.hpp"

namespace dpf_page {
// pressure turbo (bar, gauge), lambda under load, maximum cylinder correction
inline void stage2_fuel_values(unsigned* ids, const Values& v) {
    const int ambient = v.has(dpf::ambient) ? v.value(dpf::ambient) : int(standard_hpa);
    const bool hasBoost = v.has(dpf::boost), hasTarget = v.has(dpf::boost_target);
    int boost = hasBoost ? (v.value(dpf::boost) - ambient + 5) / 10 : 0;
    int target = hasTarget ? (v.value(dpf::boost_target) - ambient + 5) / 10 : 0;
    if (boost < 0) boost = 0;
    if (target < 0) target = 0;
    Stage2State state = hasBoost && hasTarget ? stage2_level(stage2_abs(boost - target), 10, 25) : stage2_neutral;
    stage2_show(ids, stage2_main, 3, stage2_number(boost, 2), hasBoost, state);

    const bool hasLambda = v.has(dpf::lambda), hasLambdaTarget = v.has(dpf::lambda_target) &&
                                                               v.value(dpf::lambda_target) > 0;
    state = hasBoost && boost >= 50 && hasLambda && hasLambdaTarget
                ? stage2_level(stage2_abs(v.value(dpf::lambda) - v.value(dpf::lambda_target)), 3, 7)
                : stage2_neutral;
    stage2_show(ids, stage2_main, 4, stage2_number(v.value(dpf::lambda), 2), hasLambda, state);

    int worst = 0;
    bool hasCorrection = false;
    for (unsigned i = 0; i < 6; ++i) {
        const unsigned metric = dpf::corr_1 + i;
        if (!v.has(metric)) continue;
        hasCorrection = true;
        const int magnitude = stage2_abs(v.value(metric));
        if (magnitude > worst) worst = magnitude;
    }
    state = hasCorrection ? stage2_level(worst, 250, 400) : stage2_neutral;
    stage2_show(ids, stage2_main, 2, stage2_number(worst, 2), hasCorrection, state);
}

// air and oil temperatures, rail pressure against its target
inline void stage2_engine(unsigned* ids, const Values& v) {
    const bool hasIntake = v.has(dpf::intake_temp);
    Stage2State state = hasIntake ? (v.value(dpf::intake_temp) <= 50 ? stage2_good :
                                     v.value(dpf::intake_temp) <= 65 ? stage2_warn : stage2_bad) : stage2_neutral;
    stage2_show(ids, stage2_main, 0, stage2_number(v.value(dpf::intake_temp), 0), hasIntake, state);
    const bool hasOil = v.has(dpf::oil_temp);
    state = hasOil ? stage2_band(v.value(dpf::oil_temp), 80, 125, 60, 140) : stage2_neutral;
    stage2_show(ids, stage2_main, 1, stage2_number(v.value(dpf::oil_temp), 0), hasOil, state);
    const bool hasRail = v.has(dpf::rail), hasRailTarget = v.has(dpf::rail_target) && v.value(dpf::rail_target) > 0;
    state = hasRail && hasRailTarget ? stage2_level(stage2_abs(v.value(dpf::rail) - v.value(dpf::rail_target)), 15, 30)
                                    : stage2_neutral;
    stage2_show(ids, stage2_main, 5, stage2_number(v.value(dpf::rail), 0), hasRail, state);
}

inline void stage2_values(unsigned* ids, const Values& v) {
    stage2_fuel_values(ids, v);
    stage2_engine(ids, v);
}
}
#endif
