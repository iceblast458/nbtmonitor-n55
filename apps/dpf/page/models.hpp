// SPDX-License-Identifier: GPL-3.0-only
// select the installed digit, caption, picture and backdrop images for the readings of one page
#ifndef APPS_DPF_PAGE_MODELS_HPP
#define APPS_DPF_PAGE_MODELS_HPP
#include "apps/dpf/page/pages.hpp"
#include "apps/dpf/page/scene.hpp"
#include "apps/dpf/page/stage2_extra.hpp"
#include "platform/sport-page/images.hpp"

namespace dpf_page {
struct Models : sport_page::ImageSet<backdrop, last_slot> {
    enum { size = last_slot - backdrop + 1 };

    void hide(unsigned model, unsigned base, unsigned cells, bool fraction = false) {
        for (unsigned i = 0; i < cells; ++i) at(model+i) = base + 11;
        if (fraction) at(model+cells) = base + 22;
    }

    // the cards and the large digits belong to the engine, turbo, injection and battery pages
    void hideCards() {
        hide(soot_cells, monitor_digits, 2, true);
        hide(ash_cells, monitor_digits, 2, true);
        hide(since_km_cells, monitor_digits, 4);
        hide(filter_cells, monitor_digits, 3);
        hide(pressure_cells, monitor_digits, 3);
        hide(interval_cells, monitor_digits, 4);
        hide(percent, big_digits, 3);
        at(photo) = blank_slot;
        at(load) = blank_slot;
    }

    // the pictures and the cylinder corrections belong to the other pages
    void nothingExtra() {
        at(picture) = pictures;
        for (unsigned i = 0; i < 6; ++i) at(corr_cells + i) = corr_blank;
    }

    // the welcome page, the fault codes, the four pages with cards and the gearbox, whose figures are texts
    void otherPage(const Values& v, unsigned page, const Scene& scene, unsigned screen) {
        if (page == welcome_page) {
            welcome_images(ids, v, scene);
        } else if (page == faults_page) {
            at(backdrop) = faults_backdrop;
            at(split_backdrop) = faults_split;
        } else if (page == stage2_page) {
            at(backdrop) = stage2_backdrops + 2 * screen;
            at(split_backdrop) = stage2_backdrops + 2 * screen + 1;
            if (screen == stage2_main) stage2_values(ids, v);
            else stage2_extra_values(ids, v, screen);
        } else {
            at(backdrop) = page_backdrops + 2 * (page - engine_page);
            at(split_backdrop) = page_backdrops + 2 * (page - engine_page) + 1;
            at(picture) = pictures + page - engine_page + 1;
            if (page != gearbox_page) page_values(ids, v, page);
        }
    }

    Models(const Values& v, unsigned page, unsigned beat = 0, const Scene& scene = Scene(), unsigned screen = 0) {
        nothingExtra();
        at(moving) = motion(v, page, beat);
        hideCards();
        otherPage(v, page, scene, screen);
        if (scene.dialog != no_dialog) at(picture) = dialogs + scene.dialog - 1;  // over the fault table
    }
};
}
#endif
