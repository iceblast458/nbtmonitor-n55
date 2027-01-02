// SPDX-License-Identifier: GPL-3.0-only
// prints the image of every model and every text for the design figures, for the previews and the panel test
#include "apps/dpf/page/models.hpp"
#include "apps/dpf/page/texts.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace dpf_page;

// the figures of a car for the design pictures
static void record(Values& values, const char* scene) {
    int figures[dpf::metric_count] = {
        284, 7, 143, 245, 6, 521, 8, 0, 90, 141, 284, 0, 0, 231, 0,
        1850, 88, 41, 32, 31, 42, 92,                       // engine
        2453, 2503, 112, 318, 24, 38, 1003,                 // turbo
        184, 42, 942, 950, 100, 35, -80, 12, 33, -150, 280, // injection
        144, 143, 6, 18, 32, -3, 82,                        // battery
        24, 24, 26, 24,                                     // tyres
        30, 168, 40, -17, 114, 75, 83, 44, 36, 21,          // gearbox: fill pressures, rapid fill times
        58, 0, 4,                                           // gearbox oil, cabin light, fault codes
        80, 4, -2, 385, 18, 112};                           // Stage 2+ targets, trims, low fuel, ignition, speed
    if (!strcmp(scene, "low")) figures[dpf::tyre_rl] = 19;
    dpf::Sample samples[dpf::metric_count];
    for (unsigned i = 0; i < dpf::metric_count; ++i) {
        samples[i].stamp_ms = 2000;
        samples[i].value = figures[i];
    }
    char line[dpf::record_bytes];
    const int size = dpf::format_record(line, sizeof line, samples);
    const char* path = "dpf-dump-record";
    FILE* file = fopen(path, "w");
    assert(size > 0 && file && fwrite(line, 1, size, file) == size_t(size) && !fclose(file));
    values.read(1000, path);
    values.read(2100, path);
    remove(path);
}

static unsigned page_of(const char* scene) {
    static const char* const names[] = {"engine", "turbo", "injection", "battery", "faults", "clear",
                                        "clearing", "gearbox", "stage2", "stage2-fuel", "stage2-thermal",
                                        "stage2-context"};
    static const unsigned pages[] = {engine_page, turbo_page, injection_page, battery_page, faults_page,
                                     faults_page, faults_page, gearbox_page, stage2_page, stage2_page, stage2_page,
                                     stage2_page};
    for (unsigned i = 0; i < sizeof pages / sizeof *pages; ++i)
        if (!strcmp(scene, names[i])) return pages[i];
    return welcome_page;
}

static dpf::Faults example() {
    static const uint32_t codes[] = {0x14001009, 0x14010108, 0x12030808, 0x11A00208};
    dpf::Faults faults;
    faults.stamp_ms = 2000;
    faults.count = 4;
    for (unsigned i = 0; i < 4; ++i) faults.code[i] = codes[i];
    return faults;
}

// usage: dump SCENE [beat], the scene being one of the names in page_of, or blank, welcome, lights, doors,
// dome, hood, boot, open, low or hazard
int main(int argc, char** argv) {
    assert(argc >= 2);
    const char* scene = argv[1];
    Values values;
    if (strcmp(scene, "blank")) record(values, scene);
    Scene shown;
    shown.doors = !strcmp(scene, "doors") ? 5 : !strcmp(scene, "open") ? 15 : 0;
    shown.hood = !strcmp(scene, "hood") || !strcmp(scene, "open");
    shown.boot = !strcmp(scene, "boot") || !strcmp(scene, "open");
    shown.lights = !strcmp(scene, "lights") || !strcmp(scene, "open");
    shown.turns = !strcmp(scene, "hazard") ? 3 : 0;
    shown.cabin = !strcmp(scene, "dome");
    shown.dialog = !strcmp(scene, "clear") ? confirm_clear : !strcmp(scene, "clearing") ? clearing_codes :
                   no_dialog;
    const unsigned page = page_of(scene), beat = argc > 2 ? atoi(argv[2]) : 0;
    const unsigned screen = !strcmp(scene, "stage2-fuel") ? stage2_fuel :
                            !strcmp(scene, "stage2-thermal") ? stage2_thermal :
                            !strcmp(scene, "stage2-context") ? stage2_context : stage2_main;
    const Models models(values, page, beat, shown, screen);
    for (unsigned model = backdrop; model <= last_slot; ++model) printf("%u %u\n", model, models.ids[model - backdrop]);
    Texts texts;
    if (strcmp(scene, "blank")) texts.compose(page, shown, example(), 0, values);
    for (unsigned i = 0; i < Texts::count; ++i) printf("text %u %s\n", Texts::model(i), texts.at(i));
    return 0;
}
