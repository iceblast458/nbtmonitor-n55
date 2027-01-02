// SPDX-License-Identifier: GPL-3.0-only
// the age and visit rules of the readings and the demand line for the diagnostic program
#include "apps/dpf/page/values.hpp"
#include <assert.h>
#include <stdlib.h>

using namespace dpf_page;

static void record(const char* path, uint64_t ms, int value) {
    dpf::Sample samples[dpf::metric_count];
    for (unsigned i = 0; i < dpf::metric_count; ++i) {
        samples[i].stamp_ms = i % 2 ? 0 : ms;
        samples[i].value = value + int(i);
    }
    char line[dpf::record_bytes];
    const int size = dpf::format_record(line, sizeof line, samples);
    const int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    assert(size > 0 && fd >= 0 && write(fd, line, size) == size && !close(fd));
}

static void ages() {
    const char* path = "dpf-test-record";
    Values v;
    unlink(path);
    v.read(10000, path);
    assert(!v.link() && !v.has(dpf::soot));
    record(path, 9999, 5);
    v.read(10100, path);
    assert(!v.link());
    record(path, 10200, 5);
    v.read(10300, path);
    assert(v.link() && v.has(dpf::soot) && !v.has(dpf::ash) && v.value(dpf::since_km) == 7);
    v.read(18199, path);
    assert(v.has(dpf::soot));
    v.read(18200, path);
    assert(!v.link());
    record(path, 20000, 5);
    v.read(19000, path);
    assert(!v.link());
    record(path, 19000, -3);
    v.read(19500, path);
    assert(v.value(dpf::soot) == -3);
    unlink(path);
    v.read(19600, path);
    assert(!v.link());
    FILE* file = fopen(path, "w");
    fputs("garbage\n", file);
    fclose(file);
    v.read(19700, path);
    assert(!v.link());
    unlink(path);
}

// what was read shows at once when a page comes up, for a minute while nothing newer comes
static void recalls() {
    const char* path = "dpf-test-record";
    dpf::Sample last[dpf::metric_count];
    memset(last, 0, sizeof last);
    Values read, up, later, over;
    read.read(10000, path);
    record(path, 10200, 5);
    read.read(10300, path);
    read.recall(last, 10300, 10000);
    unlink(path);
    up.recall(last, 500000, 0);
    assert(up.value(dpf::soot) == 5 && !up.has(dpf::ash) && !up.has(dpf::rpm) && !up.link());
    later.recall(last, 500000 + hold_ms - 1, 500000);
    over.recall(last, 500000 + hold_ms, 500000);
    assert(later.has(dpf::soot) && !over.has(dpf::soot) && over.has(dpf::fill_b));
    // the cabin light is only ever the present one
    last[dpf::cabin_light].stamp_ms = 10200;
    Values dark;
    dark.recall(last, 500000, 0);
    assert(!dark.has(dpf::cabin_light));
}

static void demands() {
    const char* path = "dpf-test-demand";
    char line[96];
    unlink(path);
    const dpf::mask_t welcome = wanted_metrics(welcome_page);
    assert(welcome == (dpf::tyre_metrics | dpf::bit(dpf::cabin_light)));
    Values().demand(5000, welcome_page, path);
    FILE* file = fopen(path, "r");
    assert(file && fgets(line, sizeof line, file));
    fclose(file);
    uint64_t ms;
    dpf::mask_t mask;
    assert(dpf::parse_demand(line, ms, mask) && ms == 5000 && mask == welcome);
    assert(access("dpf-test-demand.new", F_OK) != 0);
    const dpf::mask_t faults = wanted_metrics(faults_page);
    assert(faults == dpf::bit(dpf::fault_count));
    dpf::mask_t every = welcome | faults;
    for (unsigned page = engine_page; page < faults_page; ++page) {
        assert(!(wanted_metrics(page) & dpf::dpf_metrics));
        every |= wanted_metrics(page);
    }
    for (unsigned screen = 0; screen < stage2_screens; ++screen) every |= wanted_metrics(stage2_page, screen);
    assert(every == (dpf::all_metrics & ~dpf::dpf_metrics));
    unlink(path);  // Windows rename does not replace an existing file as POSIX rename does
    Values().demand(5200, battery_page, path);
    file = fopen(path, "r");
    assert(file && fgets(line, sizeof line, file));
    fclose(file);
    assert(dpf::parse_demand(line, ms, mask) && mask == wanted_metrics(battery_page));
    unlink(path);
    Values().demand(5400, stage2_page, stage2_context, path);
    file = fopen(path, "r");
    assert(file && fgets(line, sizeof line, file));
    fclose(file);
    assert(dpf::parse_demand(line, ms, mask) && mask == wanted_metrics(stage2_page, stage2_context));
    unlink(path);
}

int main() {
    ages();
    recalls();
    demands();
    puts("DPF values passed");
}
