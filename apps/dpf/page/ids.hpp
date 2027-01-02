// SPDX-License-Identifier: GPL-3.0-only
// the image models of the pages and the first installed image of each kind
#ifndef APPS_DPF_PAGE_IDS_HPP
#define APPS_DPF_PAGE_IDS_HPP

namespace dpf_page {
// a model of digits takes its cells from the ones up; a decimal model has one more cell for the tenths.
// iDrive draws 60 components of a page and no more: these 35 images and the 21 texts below
enum Slot {
    backdrop = 32, split_backdrop = 33, photo = 34, load = 35, percent = 36,
    soot_cells = 39, ash_cells = 42, since_km_cells = 45, filter_cells = 49, pressure_cells = 52,
    interval_cells = 55, picture = 59, moving = 60, corr_cells = 61, last_slot = 66,
    faults_button = 92  // the icon of the fault codes' button, not drawn on the page
};
// the text models: the fault table's rows and count and the gearbox's ten figures and oil temperature
enum { fault_rows = 5 };
enum Text { entry_texts = 200, state_texts = 205, count_text = 210, clutch_texts = 211, text_end = 222 };
enum Dialog { no_dialog, confirm_clear, clearing_codes };
// glyph sets hold the digits 0 to 9, a dash, a blank, ".0" to ".9" and a blank tenth; "points" sets hold "0." to "9."
enum Image {
    welcome_backdrop = 55004,  // lamps off, then on
    welcome_split = 55006, faults_backdrop = 55007, faults_split = 55008,
    blank_slot = 55011,        // an empty picture, where a page has no picture of its own
    big_digits = 55100, monitor_digits = 55130,
    page_icons = 55301,        // one for each page from the engine to the battery
    welcome_icon = 55305, faults_icon = 55306, gearbox_icon = 55307, clear_icon = 55308, stage2_icon = 55309,
    page_backdrops = 55400,    // full and split screen of each page from the engine to the gearbox
    pictures = 55410,          // nothing, then the picture of each page from the engine to the gearbox
    charges = 55420,           // on the moving layer: nothing, then the battery's window filled in ten levels
    engine_spin = 55448, turbo_spin = 55451,
    points = 55500, plus_sign = 55510, wide_digits = 55511, big_points = 55530,
    corr_dash = 55600, corr_blank = 55601, corr_below = 55602, corr_above = 55603,
    corr_values = 55610,     // -4.00 to 4.00 hundredths of 1/s² in steps of 0.05
    car_parts = 55800,       // the badge and what opens on the car, each on the model of the wheel next to it
    dialogs = 55830,         // ask to clear, clearing
    stage2_backdrops = 55840, stage2_backdrop = stage2_backdrops, stage2_split = stage2_backdrops + 1,
    stage2_good_digits = 55860, stage2_good_points = 55883,   // green, orange and red digits and points
    stage2_warn_digits = 55900, stage2_warn_points = 55923,
    stage2_bad_digits = 55940, stage2_bad_points = 55963,
    tyre_pictures = 56000,   // a block of tyre_block pictures for each wheel
    tyre_colours = 56400,    // six of the rear left tyre with the left indicators, six of the right, nine front
    cabin_colours = 56421    // the six of the rear left tyre again, over the light of the cabin
};
enum { tyre_block = 100 };
enum { charge_steps = 10, corr_limit = 400, corr_step = 5, corr_count = 2 * corr_limit / corr_step + 1 };
enum { standard_hpa = 1013 };  // the ambient pressure assumed while the control unit does not give it
enum { spin_phases = 4 };
// speeds from which a part turns a phase every beat
enum { fast_rpm = 1500, fast_krpm = 60 };
}
#endif
