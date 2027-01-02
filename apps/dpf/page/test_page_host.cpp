// SPDX-License-Identifier: GPL-3.0-only
// the real page with the app's screen: entering, the toolbar buttons and titles, leaving and entering again
#include <stdlib.h>
#include "apps/dpf/page/test_page_host.hpp"
#include "platform/sport-page/page.cpp"
#include "platform/sport-page/visit.cpp"
#include "platform/sport-page/subscriptions.cpp"
#include "platform/sport-page/tick.cpp"

using namespace sport_page;

static void others() {
    const char* const titles[] = {"Moteur", "Turbo", "Injection", "Batterie", "Boîte de vitesses"};
    for (unsigned i = 0; i < 5; ++i) {
        open(dpf_page::engine_page + i);
        assert(shows(dpf_page::page_backdrops + 2 * i, titles[i]));
        assert(bmw::models[dpf_page::picture] == dpf_page::pictures + i + 1);
        assert(bmw::models[dpf_page::faults_button] == dpf_page::faults_icon);
    }
    // the gearbox writes its figures as texts; the same button again keeps the page
    open(dpf_page::gearbox_page);
    assert(shows(dpf_page::page_backdrops + 8, "Boîte de vitesses"));
    assert(!strcmp(bmw::labels[dpf_page::clutch_texts], "    --"));
    open(dpf_page::stage2_page);
    assert(shows(dpf_page::stage2_backdrop, "Stage 2"));
    for (unsigned screen = 1; screen < dpf_page::stage2_screens; ++screen) {
        open(dpf_page::stage2_page);
        assert(bmw::models[dpf_page::backdrop] == dpf_page::stage2_backdrops + 2 * screen);
        assert(shows(dpf_page::stage2_backdrops + 2 * screen, "Stage 2"));
    }
    open(dpf_page::stage2_page);
    assert(shows(dpf_page::stage2_backdrop, "Stage 2"));
    open(dpf_page::battery_page);
    open(dpf_page::stage2_page);
    assert(shows(dpf_page::stage2_backdrop, "Stage 2"));
}

// the button of the fault codes turns into the bin; without a list the bin asks nothing and turns back
static void codes() {
    open(dpf_page::faults_page);
    assert(shows(dpf_page::faults_backdrop, "Codes défaut") && !bmw::labels[dpf_page::clutch_texts][0]);
    assert(bmw::models[dpf_page::faults_button] == dpf_page::faults_icon);
    assert(!strcmp(bmw::labels[dpf_page::count_text], "Lecture des codes défaut..."));
    const unsigned picture = bmw::models[dpf_page::picture];
    open(dpf_page::faults_page);
    assert(bmw::models[dpf_page::faults_button] == dpf_page::clear_icon);
    open(dpf_page::faults_page);
    assert(bmw::models[dpf_page::picture] == picture);
    assert(bmw::models[dpf_page::faults_button] == dpf_page::faults_icon);
    // another page takes the bin away
    open(dpf_page::faults_page);
    open(dpf_page::battery_page);
    assert(bmw::models[dpf_page::faults_button] == dpf_page::faults_icon);
    open(dpf_page::faults_page);
}

static void welcome(Dpf& screen) {
    press(bmw::refresh);
    bmw::dispatch();
    assert(shows(dpf_page::welcome_backdrop, "Bienvenue"));
    assert(bmw::models[dpf_page::moving] == dpf_page::tyre_pictures && !bmw::labels[dpf_page::count_text][0]);
    screen.deliver(dpf_page::Car::doors_feed, "{\"doors\":{\"driver\":1,\"passenger\":0,\"driverRear\":0}}", 0);
    screen.deliver(dpf_page::Car::headlamps, "{\"headlights\":1}", 0);
    bmw::dispatch();
    assert(bmw::models[dpf_page::moving] == dpf_page::car_parts + 1);
    assert(bmw::models[dpf_page::picture] == dpf_page::car_parts + 5);
    assert(bmw::models[dpf_page::backdrop] == dpf_page::welcome_backdrop + 1);
    // the bonnet and the trunk come from their own readings
    screen.deliver(dpf_page::Car::doors_feed, "{\"doors\":{\"driver\":0}}", 0);
    screen.deliver(dpf_page::Car::lid, "{\"lid\":1}", 0);
    screen.deliver(dpf_page::Car::trunk, "{\"trunk\":1}", 0);
    bmw::dispatch();
    assert(bmw::models[dpf_page::moving] == dpf_page::car_parts + 2);
    assert(bmw::models[dpf_page::load] == dpf_page::car_parts + 7);
    screen.deliver(dpf_page::Car::lid, "{\"lid\":0}", 0);
    screen.deliver(dpf_page::Car::trunk, "{\"trunk\":0}", 0);
    bmw::dispatch();
    assert(bmw::models[dpf_page::moving] == dpf_page::tyre_pictures);
}

// what the car says of its indicators, as the vehicle data service hands it over
static void car_says(const char* text) {
    unsigned short payload[64] = {0};
    for (unsigned i = 0; text[i] && i < 63; ++i) payload[i] = (unsigned char)text[i];
    unsigned i = 0;
    while (strcmp(bmw::properties[i].name, "controls.turnSignal")) ++i;
    assert(bmw::properties[i].interval_ms == 50);
    const bmw::CdsDelegate& handler = bmw::properties[i].handler;
    assert(handler.function(handler.object, bmw::BasicString<unsigned short>(payload)));
}

// the milliseconds until the tyre picture of the rear left wheel is that one
static unsigned until(unsigned picture, uint64_t from) {
    while (bmw::models[dpf_page::percent] != picture) {
        bmw::dispatch();
        assert(page_runtime::now_ms() < from + 2000);
    }
    return unsigned(page_runtime::now_ms() - from);
}

// hazard lights: drawn half a flash after the car says so, on their own time and not the beat's
static void hazards() {
    while (bmw::subscriptions < bmw::expected) bmw::dispatch();
    const unsigned dark = bmw::models[dpf_page::percent], lit = dark + 3;
    const uint64_t from = page_runtime::now_ms();
    car_says("{\"turnSignal\":3}");
    const unsigned on = until(lit, from), off = until(dark, from), again = until(lit, from);
    assert(on >= 340 && on < 440 && off >= 690 && off < 790);
    assert(again >= 1040 && again < 1140);
    car_says("{\"turnSignal\":0}");
    const uint64_t stopped = page_runtime::now_ms();
    assert(until(dark, stopped) < 450);
}

int main() {
    char dir[] = "dpf-page-XXXXXX";
    assert(mkdtemp(dir) && !chdir(dir));
    library("first");
    bmw::IDispatcher dispatcher;
    bmw::Bundle bundle;
    Dpf screen;
    Page page(dispatcher, "test", bundle, bundle, screen);
    bmw::expected = dpf_page::Car::feeds;
    bmw::setFocus(true);
    bmw::dispatch();
    assert(programs == 1 && !strcmp(bmw::title, "Bienvenue"));
    assert(bmw::models[dpf_page::faults_button] == dpf_page::faults_icon);
    others();
    codes();
    turns();
    // the page picked last is shown again on the next visit
    bmw::setFocus(false);
    bmw::title[0] = 0;
    bmw::setFocus(true);
    bmw::dispatch();
    bmw::dispatch();
    assert(shows(dpf_page::faults_backdrop, "Codes défaut") && programs == 2);
    welcome(screen);
    hazards();
    page.close();
    usleep(190000);
    assert(!bmw::queue.load());
    puts("DPF page entry, buttons, titles and re-entry passed");
}
