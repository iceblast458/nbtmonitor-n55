// SPDX-License-Identifier: GPL-3.0-only
// the Stage 2 and Stage 2+ screens colour their values and follow target lambda and pressure
#include "apps/dpf/page/test_readings_host.hpp"
#include "apps/dpf/page/models.hpp"
#include <initializer_list>

using namespace dpf_page;

static unsigned id(const Models& m, unsigned slot) { return m.ids[slot - backdrop]; }
static bool colour(const Models& m, unsigned slot, unsigned base) {
    return id(m, slot) >= base && id(m, slot) < base + 23;
}
static bool filled(const Models& m, unsigned slot) { return id(m, slot) != unsigned(monitor_digits) + 10; }

static void core() {
    const int good[][2] = {{dpf::boost, 2453}, {dpf::boost_target, 2453}, {dpf::ambient, 1003},
                           {dpf::rail, 942}, {dpf::rail_target, 950}, {dpf::lambda, 85},
                           {dpf::lambda_target, 85}, {dpf::intake_temp, 45}, {dpf::oil_temp, 100},
                           {dpf::corr_1, 100}, {dpf::corr_2, -50}};
    Models ok(history(good, 11), stage2_page);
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
    assert(colour(cruising, pressure_cells, monitor_digits) && filled(cruising, pressure_cells));
    const int lambdaWarn[][2] = {{dpf::boost, 2453}, {dpf::ambient, 1003}, {dpf::lambda, 100},
                                 {dpf::lambda_target, 95}};
    Models lambdaOrange(history(lambdaWarn, 4), stage2_page);
    assert(colour(lambdaOrange, pressure_cells, stage2_warn_digits));
    const int lambdaRed[][2] = {{dpf::boost, 2453}, {dpf::ambient, 1003}, {dpf::lambda, 100},
                                {dpf::lambda_target, 85}};
    Models lambdaBad(history(lambdaRed, 4), stage2_page);
    assert(colour(lambdaBad, pressure_cells, stage2_bad_digits));
}

static void fuel() {
    const int fuelGood[][2] = {{dpf::lambda_target, 80}, {dpf::low_fuel, 400}, {dpf::ignition, 18},
                               {dpf::lambda_correction, 5}, {dpf::lambda_adaptation, -5}, {dpf::fuel_temp, 50}};
    Models fuel(history(fuelGood, 6), stage2_page, 0, Scene(), stage2_fuel);
    for (const unsigned slot : {soot_cells, ash_cells, pressure_cells, interval_cells})
        assert(colour(fuel, slot, stage2_good_digits));
    assert(colour(fuel, since_km_cells, monitor_digits) && colour(fuel, filter_cells, monitor_digits));
    assert(id(fuel, soot_cells) == unsigned(stage2_good_digits)+4);
    assert(id(fuel, soot_cells+1) == unsigned(stage2_good_digits)+11);
    assert(id(fuel, soot_cells+2) == unsigned(stage2_good_digits)+12);
    assert(id(fuel, ash_cells) == unsigned(stage2_good_digits)+5);
    assert(id(fuel, ash_cells+1) == unsigned(stage2_good_digits)+11);
    assert(id(fuel, ash_cells+2) == unsigned(stage2_good_digits));
    assert(id(fuel, since_km_cells) == unsigned(monitor_digits));
    assert(id(fuel, since_km_cells+1) == unsigned(monitor_digits)+8);
    assert(id(fuel, since_km_cells+2) == unsigned(points) && id(fuel, since_km_cells+3) == unsigned(monitor_digits)+11);
    assert(id(fuel, filter_cells) == unsigned(monitor_digits)+8);
    assert(id(fuel, filter_cells+1) == unsigned(monitor_digits)+1);
    assert(id(fuel, backdrop) == stage2_backdrops + 2 && id(fuel, split_backdrop) == stage2_backdrops + 3);
    const int fuelWarn[][2] = {{dpf::low_fuel, 360}, {dpf::lambda_correction, 7},
                               {dpf::lambda_adaptation, -9}, {dpf::fuel_temp, 65}};
    Models fuelOrange(history(fuelWarn, 4), stage2_page, 0, Scene(), stage2_fuel);
    for (const unsigned slot : {soot_cells, ash_cells, pressure_cells, interval_cells})
        assert(colour(fuelOrange, slot, stage2_warn_digits));
    const int fuelBad[][2] = {{dpf::low_fuel, 340}, {dpf::lambda_correction, 11},
                              {dpf::lambda_adaptation, -11}, {dpf::fuel_temp, 75}};
    Models fuelRed(history(fuelBad, 4), stage2_page, 0, Scene(), stage2_fuel);
    for (const unsigned slot : {soot_cells, ash_cells, pressure_cells, interval_cells})
        assert(colour(fuelRed, slot, stage2_bad_digits));
}

static void thermal() {
    const int thermalGood[][2] = {{dpf::gearbox_oil, 80}, {dpf::coolant, 90}, {dpf::voltage, 140},
                                  {dpf::charge_temp, 60}, {dpf::battery_temp, 30}, {dpf::oil_pressure, 350},
                                  {dpf::oil_target, 350}};
    Models thermal(history(thermalGood, 7), stage2_page, 0, Scene(), stage2_thermal);
    for (const unsigned slot : {soot_cells, ash_cells, since_km_cells, filter_cells, pressure_cells, interval_cells})
        assert(colour(thermal, slot, stage2_good_digits));
    const int thermalWarn[][2] = {{dpf::gearbox_oil, 20}, {dpf::coolant, 60}, {dpf::voltage, 125},
                                  {dpf::charge_temp, 63}, {dpf::battery_temp, 55}, {dpf::oil_pressure, 320},
                                  {dpf::oil_target, 350}};
    Models thermalOrange(history(thermalWarn, 7), stage2_page, 0, Scene(), stage2_thermal);
    for (const unsigned slot : {soot_cells, ash_cells, since_km_cells, filter_cells, pressure_cells, interval_cells})
        assert(colour(thermalOrange, slot, stage2_warn_digits));
    const int thermalBad[][2] = {{dpf::gearbox_oil, 121}, {dpf::coolant, 118}, {dpf::voltage, 110},
                                 {dpf::charge_temp, 66}, {dpf::battery_temp, 65}, {dpf::oil_pressure, 280},
                                 {dpf::oil_target, 350}};
    Models thermalRed(history(thermalBad, 7), stage2_page, 0, Scene(), stage2_thermal);
    for (const unsigned slot : {soot_cells, ash_cells, since_km_cells, filter_cells, pressure_cells, interval_cells})
        assert(colour(thermalRed, slot, stage2_bad_digits));
    assert(id(thermal, backdrop) == stage2_backdrops + 4);
}

static void context() {
    const int context[][2] = {{dpf::speed, 112}, {dpf::outside_temp, -3}, {dpf::rpm, 1850},
                              {dpf::oil_level, 42}, {dpf::air_mass, 318}, {dpf::fuel_flow, 420}};
    Models outside(history(context, 6), stage2_page, 0, Scene(), stage2_context);
    for (const unsigned slot : {soot_cells, ash_cells, since_km_cells, filter_cells, pressure_cells, interval_cells}) {
        assert(colour(outside, slot, monitor_digits));
    }
    assert(id(outside, soot_cells) == unsigned(monitor_digits)+1);
    assert(id(outside, soot_cells+1) == unsigned(monitor_digits)+1);
    assert(id(outside, soot_cells+2) == unsigned(monitor_digits)+2);
    assert(id(outside, ash_cells) == unsigned(monitor_digits)+10);
    assert(id(outside, ash_cells+1) == unsigned(monitor_digits)+11);
    assert(id(outside, ash_cells+2) == unsigned(monitor_digits)+3);
    assert(id(outside, since_km_cells) == unsigned(monitor_digits));
    assert(id(outside, since_km_cells+3) == unsigned(monitor_digits)+1);
    assert(id(outside, filter_cells) == unsigned(monitor_digits)+2);
    assert(id(outside, filter_cells+1) == unsigned(monitor_digits)+4);
    assert(id(outside, filter_cells+2) == unsigned(monitor_digits)+11);
    assert(id(outside, pressure_cells) == unsigned(monitor_digits)+8);
    assert(id(outside, pressure_cells+2) == unsigned(monitor_digits)+3);
    assert(id(outside, interval_cells) == unsigned(monitor_digits));
    assert(id(outside, interval_cells+1) == unsigned(points)+2);
    assert(id(outside, backdrop) == stage2_backdrops + 6 && id(outside, split_backdrop) == stage2_backdrops + 7);
}

int main() {
    core();
    fuel();
    thermal();
    context();
    puts("Stage 2 and Stage 2+ colour checks passed");
}
