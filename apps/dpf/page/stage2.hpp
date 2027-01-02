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
static const Stage2Cell stage2_cells[stage2_screens][6] = {
    {{soot_cells, 2}, {ash_cells, 2}, {since_km_cells, 4}, {filter_cells, 3}, {pressure_cells, 3},
     {interval_cells, 4}},
    {{soot_cells, 3}, {ash_cells, 3}, {since_km_cells, 4}, {filter_cells, 3}, {pressure_cells, 3},
     {interval_cells, 4}},
    {{soot_cells, 3}, {ash_cells, 3}, {since_km_cells, 4}, {filter_cells, 3}, {pressure_cells, 3},
     {interval_cells, 4}},
    {{soot_cells, 3}, {ash_cells, 3}, {since_km_cells, 4}, {filter_cells, 3}, {pressure_cells, 3},
     {interval_cells, 4}}};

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

// the two wide cards hold their three cells as model 40, 39 and 41; the last is the decimal cell
inline void stage2_wide(unsigned* ids, const Number& n, bool valid, Stage2State state) {
    const unsigned base = stage2_base(state);
    for (unsigned i = 0; i < 3; ++i) ids[i] = base + 11;
    if (!valid) { ids[2] = base + 10; return; }
    int value = n.value;
    if (!n.decimals) {
        if (value > 999) value = 999;
        if (value < -99) value = -99;
        const int magnitude = stage2_abs(value);
        ids[2] = base + magnitude % 10;
        ids[0] = magnitude >= 10 ? base + (magnitude / 10) % 10 : base + 11;
        ids[1] = magnitude >= 100 ? base + (magnitude / 100) % 10 : base + 11;
        if (value < 0) ids[magnitude < 10 ? 0 : 1] = base + 10;
        return;
    }
    if (value > 999) value = 999;
    if (value < -99) value = -99;
    const int magnitude = stage2_abs(value), integer = magnitude / 10;
    ids[2] = base + 12 + magnitude % 10;
    ids[0] = base + integer % 10;
    ids[1] = integer >= 10 ? base + (integer / 10) % 10 : base + 11;
    if (value < 0) ids[1] = base + 10;
}

// every Stage 2 cell is a whole model of up to four digits with a decimal point
inline void stage2_digits(unsigned* ids, const Stage2Cell& c, const Number& n, bool valid, Stage2State state) {
    if ((c.slot == soot_cells || c.slot == ash_cells) && c.count == 3) {
        stage2_wide(ids, n, valid, state);
        return;
    }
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

inline void stage2_show(unsigned* ids, unsigned screen, unsigned index, const Number& n, bool valid,
                        Stage2State state) {
    const Stage2Cell& c = stage2_cells[screen][index];
    stage2_digits(ids + c.slot - backdrop, c, n, valid, state);
}
inline void stage2_metric(unsigned* ids, unsigned screen, unsigned index, const Values& v, unsigned metric,
                          unsigned decimals, Stage2State state) {
    const bool valid = v.has(metric);
    stage2_show(ids, screen, index, stage2_number(v.value(metric), decimals), valid, valid ? state : stage2_neutral);
}

}
#endif
