// SPDX-License-Identifier: GPL-3.0-only
// colour-coded Stage 2 checks from the values the reader already provides
#ifndef APPS_DPF_PAGE_STAGE2_HPP
#define APPS_DPF_PAGE_STAGE2_HPP
#include "apps/dpf/page/cards.hpp"
#include "apps/dpf/page/ids.hpp"
#include "apps/dpf/page/values.hpp"

namespace dpf_page {
enum Stage2State { stage2_neutral, stage2_good, stage2_warn, stage2_bad };
struct Stage2Cell { unsigned slot, count; };
static const Stage2Cell stage2_cells[6] = {{soot_cells, 2}, {ash_cells, 2}, {since_km_cells, 4},
                                           {filter_cells, 3}, {pressure_cells, 3}, {interval_cells, 4}};

inline int stage2_abs(int value) { return value < 0 ? -value : value; }
inline Number stage2_number(int value, unsigned decimals) {
    Number n = {value, decimals, false};
    return n;
}
inline Stage2State stage2_level(int deviation, int good, int warn) {
    return deviation <= good ? stage2_good : deviation <= warn ? stage2_warn : stage2_bad;
}
inline Stage2State stage2_band(int value, int low_good, int high_good, int low_warn, int high_warn) {
    return value >= low_good && value <= high_good ? stage2_good :
           value >= low_warn && value <= high_warn ? stage2_warn : stage2_bad;
}

inline unsigned stage2_base(Stage2State state) {
    return state == stage2_good ? unsigned(stage2_good_digits) :
           state == stage2_warn ? unsigned(stage2_warn_digits) :
           state == stage2_bad ? unsigned(stage2_bad_digits) : unsigned(monitor_digits);
}
inline unsigned stage2_point(Stage2State state) {
    return state == stage2_good ? unsigned(stage2_good_points) :
           state == stage2_warn ? unsigned(stage2_warn_points) :
           state == stage2_bad ? unsigned(stage2_bad_points) : unsigned(points);
}

// every Stage 2 cell is a whole model of up to four digits with a decimal point
inline void stage2_digits(unsigned* ids, const Stage2Cell& c, const Number& n, bool valid, Stage2State state) {
    const unsigned base = stage2_base(state), point = stage2_point(state);
    for (unsigned i = 0; i < c.count; ++i) ids[i] = base + 11;
    if (!valid) { ids[0] = base + 10; return; }
    const unsigned places = c.count;
    int widest = 1;
    for (unsigned i = 1; i < places; ++i) widest *= 10;
    int value = n.value;
    if (value > widest * 10 - 1) value = widest * 10 - 1;
    if (value < 1 - widest) value = 1 - widest;
    unsigned rest = value < 0 ? -value : value;
    for (unsigned p = 0; p < places; ++p) {
        const unsigned digit = rest % 10;
        rest /= 10;
        ids[p] = n.decimals && p == n.decimals ? point + digit : base + digit;
        if (rest == 0 && p >= n.decimals) {
            if (value < 0 && p + 1 < places) ids[p + 1] = base + 10;
            return;
        }
    }
}

inline void stage2_show(unsigned* ids, unsigned index, const Number& n, bool valid, Stage2State state) {
    const Stage2Cell& c = stage2_cells[index];
    stage2_digits(ids + c.slot - backdrop, c, n, valid, state);
}

// pressure turbo (bar, gauge), lambda under load, maximum cylinder correction
inline void stage2_fuel(unsigned* ids, const Values& v) {
    const int ambient = v.has(dpf::ambient) ? v.value(dpf::ambient) : int(standard_hpa);
    const bool hasBoost = v.has(dpf::boost), hasTarget = v.has(dpf::boost_target);
    int boost = hasBoost ? (v.value(dpf::boost) - ambient + 5) / 10 : 0;
    int target = hasTarget ? (v.value(dpf::boost_target) - ambient + 5) / 10 : 0;
    if (boost < 0) boost = 0;
    if (target < 0) target = 0;
    Stage2State state = hasBoost && hasTarget ? stage2_level(stage2_abs(boost - target), 10, 25) : stage2_neutral;
    stage2_show(ids, 3, stage2_number(boost, 2), hasBoost, state);

    const bool hasLambda = v.has(dpf::lambda);
    state = hasBoost && boost >= 50 && hasLambda ? stage2_band(v.value(dpf::lambda), 78, 88, 72, 95) : stage2_neutral;
    stage2_show(ids, 4, stage2_number(v.value(dpf::lambda), 2), hasLambda, state);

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
    stage2_show(ids, 2, stage2_number(worst, 2), hasCorrection, state);
}

// air and oil temperatures, rail pressure against its target
inline void stage2_engine(unsigned* ids, const Values& v) {
    const bool hasIntake = v.has(dpf::intake_temp);
    Stage2State state = hasIntake ? (v.value(dpf::intake_temp) <= 50 ? stage2_good :
                                     v.value(dpf::intake_temp) <= 65 ? stage2_warn : stage2_bad) : stage2_neutral;
    stage2_show(ids, 0, stage2_number(v.value(dpf::intake_temp), 0), hasIntake, state);
    const bool hasOil = v.has(dpf::oil_temp);
    state = hasOil ? stage2_band(v.value(dpf::oil_temp), 80, 125, 60, 140) : stage2_neutral;
    stage2_show(ids, 1, stage2_number(v.value(dpf::oil_temp), 0), hasOil, state);
    const bool hasRail = v.has(dpf::rail), hasRailTarget = v.has(dpf::rail_target) && v.value(dpf::rail_target) > 0;
    state = hasRail && hasRailTarget ? stage2_level(stage2_abs(v.value(dpf::rail) - v.value(dpf::rail_target)), 15, 30)
                                    : stage2_neutral;
    stage2_show(ids, 5, stage2_number(v.value(dpf::rail), 0), hasRail, state);
}

inline void stage2_values(unsigned* ids, const Values& v) {
    stage2_fuel(ids, v);
    stage2_engine(ids, v);
}
}
#endif
