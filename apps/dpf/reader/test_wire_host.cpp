// SPDX-License-Identifier: GPL-3.0-only
// deterministic tests of the identifier table, the reply decoding and the record lines
#include "apps/dpf/reader/profile.hpp"
#include "apps/dpf/reader/wire.hpp"
#include <assert.h>

namespace {
using namespace dpf_reader;

const dpf::mask_t off = dpf::dpf_metrics | dpf::bit(dpf::turbo_speed);
const dpf::mask_t readable = dpf::all_metrics & ~(kFollowers | off);

std::vector<uint8_t> reply(unsigned did, unsigned width, unsigned long raw) {
    const uint8_t head[] = {0xF0, 0x63, 0x71, 1, 0x0F, 0x0B, 0x12, 0, uint8_t(3 + width), 0x62, uint8_t(did >> 8),
                            uint8_t(did)};
    std::vector<uint8_t> frame(head, head + sizeof head);
    for (unsigned i = width; i > 0; --i) frame.push_back(uint8_t(raw >> (8 * (i - 1))));
    return frame;
}

int value(const Table& table, unsigned metric, unsigned long raw, Result expected = kValue) {
    const Spec& spec = table.at[metric];
    const std::vector<uint8_t> frame = reply(spec.did, spec.width, raw);
    Reading out;
    assert(decode(spec, &frame[0], frame.size(), out) == expected);
    return out.value;
}

void testDefaults() {
    Table table;
    for (unsigned i = 0; i < dpf::metric_engine; ++i) assert(!table.at[i].did && !table.at[i].choices());
    assert(value(table, dpf::rpm, 7400) == 1850);
    assert(value(table, dpf::coolant, 180) == 87 && value(table, dpf::fuel_temp, 112) == 36);
    assert(value(table, dpf::oil_pressure, 420) == 4 && value(table, dpf::oil_target, 450) == 5);
    assert(value(table, dpf::oil_level, 100) == 29 && value(table, dpf::oil_temp, 120) == 42);
    assert(value(table, dpf::boost, 1600) == 125 && value(table, dpf::boost_target, 2560) == 100);
    assert(value(table, dpf::air_mass, 250) == 25 && value(table, dpf::intake_temp, 60) == -3);
    assert(value(table, dpf::charge_temp, 16384) == 111 && value(table, dpf::ambient, 25600) == 1000);
    assert(value(table, dpf::inj_quantity, 1000) == 212 && value(table, dpf::fuel_flow, 154) == 6);
    assert(value(table, dpf::rail, 30000) == 150 && value(table, dpf::rail_target, 28000) == 140);
    assert(value(table, dpf::lambda, 4096) == 100 && value(table, dpf::corr_1, 1000) == 632);
    assert(value(table, dpf::corr_6, 0xFC18) == -632 && value(table, dpf::corr_6, 0x7FFF, kRange) == 2001);
    assert(value(table, dpf::fuel_flow, 0xFFFF, kRange) == 1001 && value(table, dpf::lambda, 0xFFFF, kRange) == 301);
    assert(value(table, dpf::voltage, 33600) == 144 && value(table, dpf::voltage_dde, 130) == 130);
    assert(value(table, dpf::current, 1000) == -180 && value(table, dpf::battery_temp, 80) == 12);
    assert(value(table, dpf::alternator, 200) == 25 && value(table, dpf::alternator, 0xFFF6, kRange) == 256);
    assert(value(table, dpf::outside_temp, 80) == 12 && value(table, dpf::battery_soc, 205) == 80);
    assert(value(table, dpf::rpm, 0xFFFF, kRange) > 8000);
    assert(value(table, dpf::coolant, 0, kRange) > 200 && value(table, dpf::voltage, 0xFFFF, kRange) > 200);
    assert(table.readable() == readable);
}

void testFrames() {
    Table table;
    const Spec& spec = table.at[dpf::rpm];
    const std::vector<uint8_t> good = reply(spec.did, spec.width, 7400);
    Reading out;
    for (size_t i = 0; i < good.size(); ++i) assert(decode(spec, &good[0], i, out) == kBad);
    for (size_t i = 0; i < good.size(); ++i) {
        std::vector<uint8_t> bad = good;
        bad[i] ^= 0x80;
        if (i != good.size() - 1 && i != good.size() - 2) assert(decode(spec, &bad[0], bad.size(), out) == kBad);
    }
    const uint8_t pending[] = {0xF0, 0x63, 0x7F, 0x31, 0x78}, refused[] = {0xF0, 0x63, 0x7F, 0x31, 0x22};
    const uint8_t denied[] = {0xF0, 0x63, 0x71, 1, 0x0F, 0x0B, 0x12, 0, 3, 0x7F, 0x22, 0x31};
    assert(decode(spec, pending, sizeof pending, out) == kPending && out.nrc == 0x78);
    assert(decode(spec, refused, sizeof refused, out) == kRefused && out.nrc == 0x22);
    assert(decode(spec, denied, sizeof denied, out) == kDenied && out.nrc == 0x31);
    Spec off_spec = spec;
    off_spec.did = 0;
    assert(decode(off_spec, &good[0], good.size(), out) == kBad);
    const std::vector<uint8_t> wrong = reply(spec.did + 1, spec.width, 7400);
    assert(decode(spec, &wrong[0], wrong.size(), out) == kBad);
    const std::vector<uint8_t> request44 = request(0x4807);
    assert(request44.size() == 12 && request44[9] == 0x22 && be16(&request44[10]) == 0x4807);
}

void testSigned() {
    Spec spec = {"x", 0x1234, 2, true, 0.5, 0, -100, 100, {0, 0}};
    Reading out;
    std::vector<uint8_t> frame = reply(0x1234, 2, 0xFFF6);
    assert(decode(spec, &frame[0], frame.size(), out) == kValue && out.value == -5 && out.raw == 0xFFF6);
    spec.is_signed = false;
    assert(decode(spec, &frame[0], frame.size(), out) == kRange);
}

void testTable() {
    Table table;
    const char* path = "test-dids.cfg";
    const char* texts[] = {
        "# comment\nsoot 44BE 2 0 0.15259 0\nash off\n\n",
        "soot 44BE 2 0 0.15259\n", "soot 44BE 3 0 1 0\n", "soot 0 2 0 1 0\n", "bogus 44BE 2 0 1 0\n",
        "soot 44BE 2 0 1 0\nsoot 44BE 2 0 1 0\n", "soot 44BE 2 2 1 0\n", "soot 44BE 2 0 0 0\n",
        "soot 44BE 2 0 1 0 1\n", "soot 44BE 2 0 nan 0\n", "soot 44BE 22 0 1 0\n", "soot GGGG 2 0 1 0\n"};
    for (unsigned i = 0; i < sizeof texts / sizeof *texts; ++i) {
        FILE* file = fopen(path, "w");
        fputs(texts[i], file);
        fclose(file);
        Table loaded;
        assert(load_table(path, loaded) == (i == 0));
        if (i == 0) assert(!loaded.at[dpf::ash].did && loaded.at[dpf::soot].did == 0x44BE);
        if (i) assert(loaded.at[dpf::soot].did == 0);
    }
    remove(path);
    assert(load_table("missing-dids.cfg", table) && table.readable() == readable);
}

void testRecords() {
    dpf::Sample samples[dpf::metric_count], back[dpf::metric_count];
    char line[dpf::record_bytes];
    memset(samples, 0, sizeof samples);
    for (unsigned i = 0; i < dpf::metric_count; ++i) { samples[i].stamp_ms = 1000 + i; samples[i].value = int(i) - 3; }
    assert(dpf::format_record(line, sizeof line, samples) > 0 && !strncmp(line, "D1 1000 -3 1001 -2 ", 19));
    assert(dpf::parse_record(line, back));
    for (unsigned i = 0; i < dpf::metric_count; ++i)
        assert(back[i].stamp_ms == samples[i].stamp_ms && back[i].value == samples[i].value);
    assert(dpf::format_record(line, 20, samples) < 0);
    const char* bad[] = {"D2 1 1\n", "D1 1 1", "D1 01 1 ", "D1 1 +1 ", "D1 1  1 ", ""};
    for (unsigned i = 0; i < sizeof bad / sizeof *bad; ++i) assert(!dpf::parse_record(bad[i], back));
    uint64_t ms;
    dpf::mask_t mask;
    assert(dpf::parse_demand("D1 1500 32767\n", ms, mask) && ms == 1500 && mask == dpf::mask_t(32767));
    assert(dpf::parse_demand("D1 5 9223372036854775808\n", ms, mask) && mask == dpf::bit(dpf::fault_count));
    assert(dpf::parse_demand("D1 5 18446744073709551615 63\n", ms, mask) && mask == dpf::all_metrics);
    assert(dpf::parse_demand("D1 5 18446744073709551615\n", ms, mask) &&
           mask == dpf::mask_t(~uint64_t(0)));
    char demand[96];
    assert(dpf::format_demand(demand, sizeof demand, 5, dpf::all_metrics) > 0);
    assert(dpf::parse_demand(demand, ms, mask) && ms == 5 && mask == dpf::all_metrics);
    const char* worse[] = {"D1 0 1\n", "D1 5 0\n", "D1 5 18446744073709551616\n", "D1 5 1", "D1 5 01\n",
                           "D1 5 1\n ", "S2 5 1\n", "D1 5 1 0 0\n", "D1 5 1 01\n", "D1 5 1 x\n"};
    for (unsigned i = 0; i < sizeof worse / sizeof *worse; ++i) assert(!dpf::parse_demand(worse[i], ms, mask));
}
}

int main() {
    testDefaults();
    testFrames();
    testSigned();
    testTable();
    testRecords();
    puts("DPF reader wire checks passed");
}
