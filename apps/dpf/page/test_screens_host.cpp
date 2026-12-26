// SPDX-License-Identifier: GPL-3.0-only
// the fault table's and the gearbox's texts and the age of the reader's list
#include "apps/dpf/page/test_readings_host.hpp"
#include "apps/dpf/page/codes.hpp"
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
    texts.compose(faults_page, list(2, 100), 0);
    assert(!strcmp(texts.at(entry_texts - entry_texts), "140010   Ratés d'allumage multiples : détectés"));
    assert(!strcmp(texts.at(state_texts - entry_texts), "Actif"));
    assert(!strcmp(texts.at(state_texts + 1 - entry_texts), "Mémorisé"));
    assert(!texts.at(entry_texts + 2 - entry_texts)[0] && strstr(texts.at(count_text - entry_texts), "2 codes défaut"));
    texts.compose(faults_page, list(0, 100), 0);
    assert(!strcmp(texts.at(count_text - entry_texts), "Aucun code défaut dans le calculateur moteur"));
    // seven codes: the button again shows the last two, and then the first five
    texts.compose(faults_page, list(7, 100), 1);
    assert(!strcmp(texts.at(entry_texts - entry_texts), "130108   VANOS admission : pos. non atteinte"));
    assert(!texts.at(entry_texts + 2 - entry_texts)[0]);
    assert(strstr(texts.at(count_text - entry_texts), "page 2 sur 2"));
    texts.compose(faults_page, list(7, 100), 2);
    assert(!strncmp(texts.at(entry_texts - entry_texts), "140010   ", 9));
    assert(sizeof fault_names / sizeof *fault_names == 1378);
    assert(!strcmp(fault_name(0x021209), "DME, codage : erreur d'écriture"));
    assert(!strcmp(fault_name(0x128B01), "Lambda avant cat. : air parasite"));
    assert(!strcmp(fault_name(0x999999), "Pas de libellé court pour ce code"));
}

// the gearbox page writes a dash until a figure is read, and keeps the sign of a pressure
static void gearbox() {
    Texts texts;
    texts.compose(gearbox_page, dpf::Faults(), 0);
    assert(!strcmp(texts.at(clutch_texts - entry_texts), "    --"));
    assert(!strcmp(texts.at(clutch_texts + 9 - entry_texts), "  --") && !texts.at(count_text - entry_texts)[0]);
    const int figures[][2] = {{dpf::fill_a, -159}, {dpf::fill_b, 30}, {dpf::rapid_a, 39}};
    texts.compose(gearbox_page, dpf::Faults(), 0, history(figures, 3));
    assert(!strcmp(texts.at(clutch_texts - entry_texts), "-159"));
    assert(!strcmp(texts.at(clutch_texts + 1 - entry_texts), "    30"));
    assert(!strcmp(texts.at(clutch_texts + 5 - entry_texts), "  39"));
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
    published();
    puts("DPF texts and presses passed");
}
