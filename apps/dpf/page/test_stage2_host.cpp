// SPDX-License-Identifier: GPL-3.0-only
// the Stage 2 page colours the six values green, amber or red from the targets already read
#include "apps/dpf/page/test_readings_host.hpp"
#include "apps/dpf/page/models.hpp"
#include <initializer_list>

using namespace dpf_page;

static unsigned id(const Models& m, unsigned slot) { return m.ids[slot - backdrop]; }
static bool colour(const Models& m, unsigned slot, unsigned base) {
    return id(m, slot) >= base && id(m, slot) < base + 23;
}

int main() {
    const int good[][2] = {{dpf::boost, 2453}, {dpf::boost_target, 2453}, {dpf::ambient, 1003},
                           {dpf::rail, 942}, {dpf::rail_target, 950}, {dpf::lambda, 85},
                           {dpf::intake_temp, 45}, {dpf::oil_temp, 100}, {dpf::corr_1, 100},
                           {dpf::corr_2, -50}};
    Models ok(history(good, 10), stage2_page);
    for (const unsigned slot : {soot_cells, ash_cells, since_km_cells, filter_cells, pressure_cells, interval_cells})
        assert(colour(ok, slot, stage2_good_digits));
    const int warn[][2] = {{dpf::boost, 2453}, {dpf::boost_target, 2603}, {dpf::ambient, 1003}};
    Models orange(history(warn, 3), stage2_page);
    assert(colour(orange, filter_cells, stage2_warn_digits));
    const int bad[][2] = {{dpf::rail, 942}, {dpf::rail_target, 1000}};
    Models red(history(bad, 2), stage2_page);
    assert(colour(red, interval_cells, stage2_bad_digits));
    Models none(Values(), stage2_page);
    assert(id(none, soot_cells) == unsigned(monitor_digits) + 10);
    const int idle[][2] = {{dpf::lambda, 100}};
    Models cruising(history(idle, 1), stage2_page);
    assert(colour(cruising, pressure_cells, monitor_digits));
    puts("Stage 2 colour checks passed");
}
