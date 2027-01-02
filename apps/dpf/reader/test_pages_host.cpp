// SPDX-License-Identifier: GPL-3.0-only
// the values of the other pages: another width is not an error, and their refusal never asks for a session
#include "apps/dpf/reader/test_diesel_host.hpp"
#include <string>

namespace {
using namespace session_test;

const std::vector<uint8_t> bad(denied, denied + sizeof denied);
const dpf::mask_t engine = dpf::bit(dpf::rpm) | dpf::bit(dpf::coolant);

// the value in one byte more than the table says: left out, logged with the reply, and the session goes on
void testWidth() {
    Table table = diesel();
    Session s(table);
    Samples out;
    Spec wide = table.at[dpf::rpm];
    wide.width = 4;
    assert(read(s, out, reply(table.at[dpf::soot], 1861), 500, dpf::bit(dpf::soot)));
    for (unsigned i = 0; i < 2 * kMaxErrors; ++i) {
        assert(read(s, out, reply(wide, 9000), 1000 + 1000 * i, dpf::bit(dpf::rpm)));
        assert(std::string(s.event().error) == "width" && s.event().size == 16 && !out.at[dpf::rpm].stamp_ms);
    }
    assert(s.status() == kOk);
}

// after the filter answered, a page whose values are all refused waits and asks again, without a session
void testRefusedPage() {
    Table table = diesel();
    Session s(table);
    Samples out;
    assert(read(s, out, reply(table.at[dpf::soot], 1861), 1000, dpf::bit(dpf::soot)));
    assert(read(s, out, bad, 2000, engine) && read(s, out, bad, 3000, engine));
    assert(!s.queue(engine, 4000) && !s.queue(engine, 2000 + kAgainMs - 1));
    assert(s.queue(engine, 3000 + kAgainMs) && !s.event().wake && s.spec().did == 0x427F);
}

// nothing has answered yet: whatever the page, the filter's six are asked first, then the extended session
void testNothingYet() {
    Table table = diesel();
    Session s(table);
    Samples out;
    for (unsigned i = 0; i < 12; ++i) {
        assert(read(s, out, bad, 1000 + 500 * i, engine) && !s.event().wake);
        assert(dpf::monitor_metrics & dpf::bit(s.event().metric));
    }
    assert(s.queue(engine, 8000) && s.event().wake && s.spec().did == kExtended);
}

// every value of the table is scaled into its plausible range, and the corrections keep their sign
void testScales() {
    Table table = diesel();
    assert(table.readable() == (dpf::all_metrics & ~kFollowers));
    Reading out;
    const std::vector<uint8_t> high = reply(table.at[dpf::corr_1], 0x807E);
    assert(decode(table.at[dpf::corr_1], &high[0], high.size(), out) == kValue && out.value == 38);
    const std::vector<uint8_t> low = reply(table.at[dpf::corr_2], 0x7F78);
    assert(decode(table.at[dpf::corr_2], &low[0], low.size(), out) == kValue && out.value == -42);
    const std::vector<uint8_t> speed = reply(table.at[dpf::rpm], 20206);
    assert(decode(table.at[dpf::rpm], &speed[0], speed.size(), out) == kValue && out.value == 1850);
    const std::vector<uint8_t> volts = reply(table.at[dpf::voltage], 33600);
    assert(decode(table.at[dpf::voltage], &volts[0], volts.size(), out) == kValue && out.value == 144);
}

// the gearbox page: the clutches' pause leaves the oil temperature its read instead of starving it
void testGearPause() {
    Table table = diesel();
    Session s(table);
    Samples out;
    const dpf::mask_t page = dpf::gearbox_metrics;
    unsigned reads[dpf::metric_count] = {0};
    for (long long time = 1000; time < 61000; time += 200) {
        if (!s.queue(page, time) || !s.begin(page, time)) continue;
        const unsigned metric = s.metric();
        const std::vector<uint8_t> frame = reply(s.spec(), plausible(metric));
        s.receive(&frame[0], frame.size(), time + 30);
        s.sent(true, time + 45);
        assert(s.take(out, time + 50));
        ++reads[metric];
    }
    // the temperature once a round with the clutches, not over and over while they pause
    assert(reads[dpf::rapid_a] > 10 && reads[dpf::gearbox_oil] + 1 >= reads[dpf::rapid_a]);
    assert(reads[dpf::gearbox_oil] <= reads[dpf::rapid_a] + 1);
}
}

int main() {
    testWidth();
    testRefusedPage();
    testNothingYet();
    testScales();
    testGearPause();
    puts("DPF reader page value checks passed");
}
