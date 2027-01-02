// SPDX-License-Identifier: GPL-3.0-only
// the engine footer guides warm-up from the temperatures already shown, without asking for anything else
#include "apps/dpf/page/test_readings_host.hpp"
#include <string.h>

using namespace dpf_page;

static void check(const int (*figures)[2], unsigned count, const char* expected) {
    Values values;
    if (count) values = history(figures, count);
    Texts texts;
    texts.compose(engine_page, Scene(), dpf::Faults(), 0, values);
    assert(!strcmp(texts.at(count_text - entry_texts), expected));
}

int main() {
    check(0, 0, "Chauffe : en attente de températures");
    const int cold[][2] = {{dpf::oil_temp, 30}, {dpf::coolant, 25}};
    check(cold, 2, "Chauffe douce : huile 30/85 °C, eau 25/75 °C");
    const int warming[][2] = {{dpf::oil_temp, 70}, {dpf::coolant, 60}};
    check(warming, 2, "Chauffe : huile 70/85 °C, eau 60/75 °C");
    const int ready[][2] = {{dpf::oil_temp, 90}, {dpf::coolant, 80}};
    check(ready, 2, "Chauffe OK : huile 90/85 °C, eau 80/75 °C");
    const int oilOnly[][2] = {{dpf::oil_temp, 90}};
    check(oilOnly, 1, "Chauffe OK : huile 90/85 °C, eau --/75 °C");
    puts("warm-up guide passed");
}
