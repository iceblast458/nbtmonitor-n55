// SPDX-License-Identifier: GPL-3.0-only
// the installed images chosen for each page, their blank state and the buttons that switch the page
#include "apps/dpf/page/dpf.hpp"
#include <assert.h>
#include <stdlib.h>

using namespace dpf_page;

static unsigned id(const unsigned* ids, unsigned slot) { return ids[slot - backdrop]; }

// the figures of the design pictures, one for each metric of the reader
static Values design() {
    const int figures[dpf::metric_count] = {
        284, 7, 143, 245, 6, 521, 8, 0, 90, 141, 284, 0, 0, 231, 0,
        1850, 88, 41, 32, 31, 42, 92,                       // engine
        2453, 2503, 112, 318, 24, 38, 1003,                 // turbo
        184, 42, 942, 950, 100, 35, -80, 12, 33, -150, 280, // injection
        144, 143, 6, 18, 32, -3, 82,                        // battery
        24, 24, 26, 24,                                     // tyres
        30, 168, 40, -17, 114, 75, 83, 44, 36, 21,          // gearbox
        58, 0, 4};                                          // gearbox oil, cabin light, fault codes
    dpf::Sample samples[dpf::metric_count];
    for (unsigned i = 0; i < dpf::metric_count; ++i) {
        samples[i].stamp_ms = 2000;
        samples[i].value = figures[i];
    }
    char line[dpf::record_bytes];
    const int size = dpf::format_record(line, sizeof line, samples);
    const int fd = open("dpf-models-record", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    assert(size > 0 && fd >= 0 && write(fd, line, size) == size && !close(fd));
    Values v;
    v.read(1000, "dpf-models-record");
    v.read(2100, "dpf-models-record");
    assert(v.link());
    return v;
}

static void engine() {
    const Models m(design(), engine_page);
    const unsigned d = monitor_digits, blank = d + 11;
    assert(id(m.ids, backdrop) == page_backdrops && id(m.ids, split_backdrop) == page_backdrops + 1);
    assert(id(m.ids, picture) == pictures + 1 && id(m.ids, photo) == blank_slot && id(m.ids, load) == blank_slot);
    assert(id(m.ids, soot_cells) == d + 8 && id(m.ids, soot_cells+1) == blank);
    assert(id(m.ids, soot_cells+2) == wide_digits + 8 && id(m.ids, ash_cells) == d + 4);
    assert(id(m.ids, ash_cells+1) == blank && id(m.ids, ash_cells+2) == wide_digits + 1);
    // 1850 rpm, 32 and 31 with a decimal place, 42 percent and 92 degrees in the centre
    assert(id(m.ids, since_km_cells) == d && id(m.ids, since_km_cells+1) == d + 5);
    assert(id(m.ids, since_km_cells+2) == d + 8 && id(m.ids, since_km_cells+3) == d + 1);
    assert(id(m.ids, filter_cells) == d + 2 && id(m.ids, filter_cells+1) == points + 3);
    assert(id(m.ids, filter_cells+2) == blank && id(m.ids, pressure_cells) == d + 1);
    assert(id(m.ids, pressure_cells+1) == points + 3 && id(m.ids, pressure_cells+2) == blank);
    assert(id(m.ids, interval_cells) == d + 2 && id(m.ids, interval_cells+1) == d + 4);
    assert(id(m.ids, interval_cells+2) == blank && id(m.ids, interval_cells+3) == blank);
    assert(id(m.ids, percent) == big_digits + 2 && id(m.ids, percent+1) == big_digits + 9);
    assert(id(m.ids, percent+2) == big_digits + 11 && id(m.ids, moving) == charges);
}

static void welcome() {
    const Models m(design(), welcome_page);
    assert(id(m.ids, backdrop) == welcome_backdrop && id(m.ids, split_backdrop) == welcome_split);
    assert(id(m.ids, soot_cells) == monitor_digits + 11 && id(m.ids, soot_cells+2) == monitor_digits + 22);
    // 2.4, 2.4, 2.6 and 2.4 bar: green tyres on the four wheels and the pair of front ones on the large models
    assert(id(m.ids, moving) == tyre_pictures + 34 && id(m.ids, picture) == tyre_pictures + tyre_block + 34);
    assert(id(m.ids, load) == tyre_pictures + 2*tyre_block + 36);
    assert(id(m.ids, photo) == tyre_pictures + 3*tyre_block + 34);
    assert(id(m.ids, percent) == tyre_colours + 1 && id(m.ids, percent+1) == tyre_colours + 7);
    assert(id(m.ids, percent+2) == tyre_colours + 16 && id(m.ids, corr_cells) == corr_blank);
}

static void others() {
    const Models gearbox(design(), gearbox_page);
    assert(id(gearbox.ids, backdrop) == page_backdrops + 8 && id(gearbox.ids, split_backdrop) == page_backdrops + 9);
    assert(id(gearbox.ids, picture) == pictures + 5 && id(gearbox.ids, percent) == big_digits + 11);
    assert(id(gearbox.ids, photo) == blank_slot && id(gearbox.ids, load) == blank_slot);
    assert(id(gearbox.ids, soot_cells) == monitor_digits + 11);
    assert(id(gearbox.ids, interval_cells+3) == monitor_digits + 11);
    const Models faults(design(), faults_page);
    assert(id(faults.ids, backdrop) == faults_backdrop && id(faults.ids, split_backdrop) == faults_split);
    assert(id(faults.ids, picture) == pictures && id(faults.ids, percent) == big_digits + 11);
    Scene dialog;
    dialog.dialog = confirm_clear;
    assert(id(Models(design(), faults_page, 0, dialog).ids, picture) == dialogs);
    dialog.dialog = clearing_codes;
    assert(id(Models(design(), faults_page, 0, dialog).ids, picture) == dialogs + 1);
}

// the installed state is the welcome page without any value: a dash beside each wheel
static void blankAndButtons() {
    sport_page::Dpf screen;
    unsigned empty[64], ids[64];
    screen.blank(empty);
    assert(screen.first() == 32 && screen.count() == 35 && !screen.readings() && screen.program());
    assert(id(empty, backdrop) == welcome_backdrop && id(empty, split_backdrop) == welcome_split);
    assert(id(empty, moving) == tyre_pictures && id(empty, picture) == tyre_pictures + tyre_block);
    assert(id(empty, load) == tyre_pictures + 2*tyre_block && id(empty, photo) == tyre_pictures + 3*tyre_block);
    assert(id(empty, soot_cells) == monitor_digits + 11 && id(empty, soot_cells+2) == monitor_digits + 22);
    assert(id(empty, percent) == tyre_colours && id(empty, percent+1) == tyre_colours + 6u);
    assert(id(empty, percent+2) == tyre_colours + 12u && id(empty, corr_cells + 5) == corr_blank);
    // the backdrops and the large pictures are written before the figures
    for (unsigned slot = backdrop; slot <= last_slot; ++slot) {
        const bool large = slot <= load || slot == picture || slot == moving;
        assert(screen.early(slot - backdrop) == large);
    }
    screen.select(SportData(), ids);
    assert(!memcmp(ids, empty, screen.count() * sizeof(unsigned)));
    screen.pick(engine_page);
    screen.select(SportData(), ids);
    assert(id(ids, backdrop) == page_backdrops && id(ids, split_backdrop) == page_backdrops + 1);
    assert(id(ids, soot_cells) == monitor_digits + 10 && id(ids, percent) == big_digits + 10);
    assert(id(ids, photo) == blank_slot && id(ids, picture) == pictures + 1);
    // the same button again keeps the page and its empty figures
    screen.pick(engine_page);
    screen.select(SportData(), ids);
    assert(id(ids, backdrop) == page_backdrops && id(ids, picture) == pictures + 1);
    screen.enter();
    screen.select(SportData(), ids);
    assert(id(ids, backdrop) == page_backdrops);
    screen.flag();
    screen.select(SportData(), ids);
    assert(!memcmp(ids, empty, screen.count() * sizeof(unsigned)));
}

int main() {
    engine();
    welcome();
    others();
    blankAndButtons();
    unlink("dpf-models-record");
    puts("DPF models passed");
}
