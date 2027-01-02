// SPDX-License-Identifier: GPL-3.0-only
// the words the text models show: the fault table, the engine warm-up guide and the gearbox's figures
#ifndef APPS_DPF_PAGE_TEXTS_HPP
#define APPS_DPF_PAGE_TEXTS_HPP
#include "apps/dpf/faults.hpp"
#include "apps/dpf/page/fault_names.hpp"
#include "apps/dpf/page/scene.hpp"
#include <stdlib.h>
#include <string.h>

namespace dpf_page {
class Texts {
public:
    enum { count = text_end - entry_texts, bytes = 96 };
    enum { warm_oil_temp = 85, warm_coolant_temp = 75, cold_oil_temp = 40, cold_coolant_temp = 50 };
    Texts() { clear(); }
    const char* at(unsigned i) const { return text_[i]; }
    static unsigned model(unsigned i) { return entry_texts + i; }

    // screen: which rows of fault codes, five at a time
    void compose(unsigned page, const Scene& scene, const dpf::Faults& faults, unsigned screen,
                 const Values& values = Values()) {
        clear();
        if (page == faults_page && scene.dialog == no_dialog) rows(faults, screen);
        if (page == engine_page) warmup(values);
        if (page == gearbox_page) clutches(values);
    }
    // the screens the fault table needs for its codes
    static unsigned pages(unsigned listed) { return (listed + fault_rows - 1) / fault_rows; }

private:
    void clear() {
        for (unsigned i = 0; i < count; ++i) text_[i][0] = 0;
    }
    char* slot(unsigned model) { return text_[model - entry_texts]; }

    void rows(const dpf::Faults& faults, unsigned screen) {
        if (!faults.stamp_ms) {
            snprintf(slot(count_text), bytes, "Lecture des codes défaut...");
            return;
        }
        const unsigned listed = faults.listed();
        const unsigned first = listed ? screen * fault_rows % (pages(listed) * fault_rows) : 0;
        for (unsigned row = 0; row < fault_rows && first + row < listed; ++row) {
            const uint32_t entry = faults.code[first + row];
            const unsigned status = entry & 0xFF;
            const char* state = status & dpf::fault_failed_now ? "Actif" :
                                status & dpf::fault_confirmed ? "Mémorisé" : "En attente";
            snprintf(slot(entry_texts + row), bytes, "%06lX   %s", (unsigned long)(entry >> 8), fault_name(entry >> 8));
            snprintf(slot(state_texts + row), bytes, "%s", state);
        }
        if (!faults.count) snprintf(slot(count_text), bytes, "Aucun code défaut dans le calculateur moteur");
        else if (pages(listed) == 1)
            snprintf(slot(count_text), bytes, "%u code%s défaut dans le calculateur moteur", faults.count,
                     faults.count == 1 ? "" : "s");
        else
            snprintf(slot(count_text), bytes, "%u codes défaut, page %u sur %u : appuyez de nouveau", faults.count,
                     first / fault_rows + 1, pages(listed));
    }

    // a warm-up guide in the engine page's free footer: target values are defaults from the Temps idea,
    // not a BMW instruction and not a time estimate
    void warmup(const Values& v) {
        char oil[32], coolant[32];
        const bool hasOil = v.has(dpf::oil_temp), hasCoolant = v.has(dpf::coolant);
        if (!hasOil && !hasCoolant) {
            snprintf(slot(count_text), bytes, "Chauffe : en attente de températures");
            return;
        }
        if (hasOil) snprintf(oil, sizeof oil, "huile %d/%d °C", v.value(dpf::oil_temp), int(warm_oil_temp));
        else snprintf(oil, sizeof oil, "huile --/%d °C", int(warm_oil_temp));
        if (hasCoolant)
            snprintf(coolant, sizeof coolant, "eau %d/%d °C", v.value(dpf::coolant), int(warm_coolant_temp));
        else snprintf(coolant, sizeof coolant, "eau --/%d °C", int(warm_coolant_temp));
        const bool ready = (!hasOil || v.value(dpf::oil_temp) >= warm_oil_temp) &&
                           (!hasCoolant || v.value(dpf::coolant) >= warm_coolant_temp);
        const bool cold = (!hasOil || v.value(dpf::oil_temp) < cold_oil_temp) &&
                          (!hasCoolant || v.value(dpf::coolant) < cold_coolant_temp);
        const char* state = ready ? "Chauffe OK" : cold ? "Chauffe douce" : "Chauffe";
        snprintf(slot(count_text), bytes, "%s : %s, %s", state, oil, coolant);
    }

    // five fill pressures in mbar, five rapid fill times in ms and the gearbox oil temperature in degrees Celsius
    void clutches(const Values& v) {
        for (unsigned i = 0; i < 11; ++i) {
            const unsigned metric = i < 10 ? unsigned(dpf::fill_a) + i : unsigned(dpf::gearbox_oil);
            char* out = slot(clutch_texts + i);
            // two spaces for each missing digit put the figures against their unit
            char figure[16] = "--";
            if (v.has(metric)) snprintf(figure, sizeof figure, "%d", v.value(metric));
            const int missing = (i < 5 ? 4 : 3) - int(strlen(figure));
            snprintf(out, bytes, "%*s%s", missing > 0 ? 2 * missing : 0, "", figure);
        }
    }

    char text_[count][bytes];
};
}
#endif
