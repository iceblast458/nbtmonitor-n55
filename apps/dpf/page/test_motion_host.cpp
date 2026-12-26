// SPDX-License-Identifier: GPL-3.0-only
// what moves on each page for the readings it has, beat by beat
#include "apps/dpf/page/dpf.hpp"
#include <assert.h>
#include <stdlib.h>

using namespace dpf_page;

struct Reading {
    unsigned metric;
    int value;
};

// the values of a visit that got these readings and no others
static Values got(Reading a, Reading b = Reading(), Reading c = Reading()) {
    const Reading all[] = {a, b, c};
    dpf::Sample samples[dpf::metric_count] = {};
    for (unsigned i = 0; i < 3; ++i) {
        if (i && !all[i].metric) continue;
        samples[all[i].metric].stamp_ms = 2000;
        samples[all[i].metric].value = all[i].value;
    }
    char line[dpf::record_bytes];
    const int size = dpf::format_record(line, sizeof line, samples);
    const int fd = open("dpf-motion-record", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    assert(size > 0 && fd >= 0 && write(fd, line, size) == size && !close(fd));
    Values v;
    v.read(1000, "dpf-motion-record");
    v.read(2100, "dpf-motion-record");
    return v;
}

static void turningParts() {
    const Reading off = {dpf::rpm, 0}, slow = {dpf::rpm, 800}, fast = {dpf::rpm, 2000};
    assert(motion(got(off), engine_page, 2) == charges);
    assert(motion(got(slow), engine_page, 2) == charges);
    assert(motion(got(slow), engine_page, 3) == engine_spin);
    assert(motion(got(slow), engine_page, 6) == engine_spin + 1);
    assert(motion(got(fast), engine_page, 2) == engine_spin);
    assert(motion(got(fast), engine_page, 6) == engine_spin + 2);
    assert(motion(got(fast), engine_page, 8) == charges);
    const Reading air = {dpf::air_mass, 200}, stopped = {dpf::air_mass, 0}, high = {dpf::turbo_speed, 112};
    assert(motion(got(stopped), turbo_page, 2) == charges);
    assert(motion(got(air), turbo_page, 3) == turbo_spin);
    assert(motion(got(air, high), turbo_page, 2) == turbo_spin);
}

static void stillPages() {
    const Reading fuel = {dpf::inj_quantity, 180};
    for (unsigned beat = 0; beat < 9; ++beat) assert(motion(got(fuel), injection_page, beat) == charges);
    const Reading charge = {dpf::battery_soc, 82};
    assert(motion(got(charge), battery_page, 3) == charges);
    for (unsigned page = 0; page < page_count; ++page)
        assert(motion(Values(), page, 1) == charges);
    const Models models(got(Reading{dpf::rpm, 800}), engine_page, 3);
    assert(models.ids[moving - backdrop] == engine_spin);
}

int main() {
    char dir[] = "dpf-motion-XXXXXX";
    assert(mkdtemp(dir) && !chdir(dir));
    turningParts();
    stillPages();
    puts("DPF moving parts passed");
}
