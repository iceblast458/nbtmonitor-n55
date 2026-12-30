// SPDX-License-Identifier: GPL-3.0-only
// the fault table's and the gearbox's texts, the presses that clear the codes and the age of the reader's list
#include "apps/dpf/page/actions.hpp"
#include "apps/dpf/page/test_readings_host.hpp"
#include "apps/dpf/page/texts.hpp"
#include <assert.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

using namespace dpf_page;

static dpf::Faults list(unsigned count, uint64_t stamp) {
    static const unsigned long codes[] = {0x140010, 0x140101, 0x120308, 0x120208, 0x11A002, 0x130108, 0x1C0102};
    dpf::Faults faults;
    faults.stamp_ms = stamp;
    faults.count = count;
    for (unsigned i = 0; i < count && i < dpf::max_faults; ++i)
        faults.code[i] = (codes[i % (sizeof codes / sizeof *codes)] << 8) | (i ? 8 : 9);
    return faults;
}

static void table() {
    Texts texts;
    Scene scene;
    texts.compose(faults_page, scene, list(2, 100), 0);
    assert(!strcmp(texts.at(entry_texts - entry_texts), "140010   Ratés d'allumage multiples : détectés"));
    assert(!strcmp(texts.at(state_texts - entry_texts), "Actif"));
    assert(!strcmp(texts.at(state_texts + 1 - entry_texts), "Mémorisé"));
    assert(!texts.at(entry_texts + 2 - entry_texts)[0] && strstr(texts.at(count_text - entry_texts), "2 codes défaut"));
    texts.compose(faults_page, scene, list(0, 100), 0);
    assert(!strcmp(texts.at(count_text - entry_texts), "Aucun code défaut dans le calculateur moteur"));
    // seven codes: the button again shows the last two, and then the first five
    texts.compose(faults_page, scene, list(7, 100), 1);
    assert(!strcmp(texts.at(entry_texts - entry_texts), "130108   VANOS admission : pos. non atteinte"));
    assert(!texts.at(entry_texts + 2 - entry_texts)[0]);
    assert(strstr(texts.at(count_text - entry_texts), "page 2 sur 2"));
    texts.compose(faults_page, scene, list(7, 100), 2);
    assert(!strncmp(texts.at(entry_texts - entry_texts), "140010   ", 9));
    // a confirmation dialog hides the table but keeps the French fault-name table intact
    scene.dialog = confirm_clear;
    texts.compose(faults_page, scene, list(2, 100), 0);
    assert(!texts.at(entry_texts - entry_texts)[0] && !texts.at(count_text - entry_texts)[0]);
    assert(sizeof fault_names / sizeof *fault_names == 1378);
    assert(!strcmp(fault_name(0x021209), "DME, codage : erreur d'écriture"));
    assert(!strcmp(fault_name(0x128B01), "Lambda avant cat. : air parasite"));
    assert(!strcmp(fault_name(0x999999), "Pas de libellé court pour ce code"));
}

// the gearbox page writes a dash until a figure is read, and keeps the sign of a pressure
static void gearbox() {
    Texts texts;
    texts.compose(gearbox_page, Scene(), dpf::Faults(), 0);
    assert(!strcmp(texts.at(clutch_texts - entry_texts), "    --"));
    assert(!strcmp(texts.at(clutch_texts + 9 - entry_texts), "  --") && !texts.at(count_text - entry_texts)[0]);
    const int figures[][2] = {{dpf::fill_a, -159}, {dpf::fill_b, 30}, {dpf::rapid_a, 39}};
    texts.compose(gearbox_page, Scene(), dpf::Faults(), 0, history(figures, 3));
    assert(!strcmp(texts.at(clutch_texts - entry_texts), "-159"));
    assert(!strcmp(texts.at(clutch_texts + 1 - entry_texts), "    30"));
    assert(!strcmp(texts.at(clutch_texts + 5 - entry_texts), "  39"));
    const int oil[][2] = {{dpf::gearbox_oil, 58}};
    texts.compose(gearbox_page, Scene(), dpf::Faults(), 0, history(oil, 1));
    assert(!strcmp(texts.at(clutch_texts + 10 - entry_texts), "  58"));
}

// the first press turns the button into the bin, the second asks, and only a later one sends the request
static void presses() {
    const char* path = "dpf-test-clear";
    Actions actions;
    actions.press();
    actions.step(1000, list(3, 900), path);
    assert(actions.armed() && actions.dialog() == no_dialog);
    actions.press();
    actions.step(2000, list(3, 1900), path);
    assert(actions.dialog() == confirm_clear && access(path, F_OK) != 0);
    // a press right after the question does not count, and an unanswered question lapses
    actions.press();
    actions.step(2000 + guard_ms - 1, list(3, 1900), path);
    assert(actions.dialog() == confirm_clear && access(path, F_OK) != 0);
    actions.step(2000 + confirm_ms, list(3, 9900), path);
    assert(actions.dialog() == no_dialog && !actions.armed() && access(path, F_OK) != 0);
    // without codes there is nothing to ask
    actions.press();
    actions.step(11000, list(0, 10900), path);
    actions.press();
    actions.step(11100, list(0, 10900), path);
    assert(actions.dialog() == no_dialog && !actions.armed());
    actions.press();
    actions.step(12000, list(3, 11900), path);
    actions.press();
    actions.step(13000, list(3, 12900), path);
    actions.press();
    actions.step(13000 + guard_ms, list(3, 14900), path);
    assert(actions.dialog() == clearing_codes && !actions.armed() && access(path, F_OK) == 0);
    FILE* file = fopen(path, "r");
    char line[32];
    uint64_t ms;
    assert(file && fgets(line, sizeof line, file) && dpf::parse_clear(line, ms) && ms == 15000 && !fclose(file));
    actions.press();
    assert(!actions.armed());
    actions.step(16000, list(0, 15500), path);
    assert(actions.dialog() == no_dialog);
    unlink(path);
    // leaving the page forgets the bin and the question
    actions.press();
    actions.cancel();
    assert(!actions.armed());
}

// a list counts when the reader wrote it during this visit and not long ago
static void published() {
    const char* path = "dpf-test-faults";
    char line[dpf::faults_bytes];
    const int size = dpf::format_faults(line, sizeof line, list(2, 5000));
    const int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    assert(size > 0 && fd >= 0 && write(fd, line, size) == size && !close(fd));
    assert(read_faults(4000, 6000, path).count == 2);
    assert(!read_faults(5001, 6000, path).stamp_ms && !read_faults(4000, 5000 + faults_age_ms, path).stamp_ms);
    unlink(path);
    assert(!read_faults(4000, 6000, path).stamp_ms);
}

int main() {
    char dir[] = "dpf-screens-XXXXXX";
    assert(mkdtemp(dir) && !chdir(dir));
    table();
    gearbox();
    presses();
    published();
    puts("DPF texts and presses passed");
}
