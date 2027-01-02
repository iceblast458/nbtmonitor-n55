// SPDX-License-Identifier: GPL-3.0-only
// only a complete list may be cleared, and a list that changes drops the bin or the question
#include "apps/dpf/page/actions.hpp"
#include <assert.h>
#include <stdlib.h>
#include <unistd.h>

using namespace dpf_page;

static dpf::Faults list(unsigned count, uint64_t stamp) {
    dpf::Faults faults;
    faults.stamp_ms = stamp;
    faults.count = count;
    for (unsigned i = 0; i < faults.listed(); ++i) faults.code[i] = (0x140010 + 0x100*i) << 8 | (i ? 8 : 9);
    return faults;
}

int main() {
    char dir[] = "dpf-guards-XXXXXX";
    assert(mkdtemp(dir) && !chdir(dir));
    const char* path = "dpf-test-clear";
    Actions actions;
    actions.press();
    actions.press();
    actions.step(1000, list(dpf::max_faults + 1, 900), path);
    assert(!actions.armed() && actions.dialog() == no_dialog && access(path, F_OK) != 0);
    actions.press();
    actions.step(2000, list(3, 1900), path);
    actions.press();
    actions.step(3000, list(3, 2900), path);
    assert(actions.dialog() == confirm_clear);
    // another status for the same codes keeps the question
    dpf::Faults same = list(3, 3900);
    same.code[0] = (same.code[0] & 0xFFFFFF00u) | 0x2Cu;
    assert(!actions.renew(same, list(3, 2900)) && actions.dialog() == confirm_clear);
    // another list cancels it, so the next press cannot clear codes that were not shown
    assert(actions.renew(list(4, 4900), list(3, 2900)) && actions.dialog() == no_dialog && !actions.armed());
    actions.step(4900, list(4, 4900), path);
    assert(access(path, F_OK) != 0);
    puts("DPF clearing guards passed");
}
