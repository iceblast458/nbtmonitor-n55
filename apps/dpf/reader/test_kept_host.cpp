// SPDX-License-Identifier: GPL-3.0-only
// the copy of the fault codes is on the flash before they are cleared, and without all of them none is cleared
#undef NDEBUG
#include "apps/dpf/reader/files.hpp"
#include <assert.h>

using namespace dpf_reader;

int main() {
    dpf::Faults faults;
    const char* path = "test-cleared-faults";
    assert(!keepFaults(faults, path) && access(path, F_OK));
    faults.stamp_ms = 5;
    faults.count = 2;
    faults.code[0] = 0x2457002F;
    faults.code[1] = 0x2458002F;
    assert(!keepFaults(faults, "missing/folder/file") && keepFaults(faults, path));
    char line[dpf::faults_bytes] = {};
    const int fd = open(path, O_RDONLY);
    assert(fd >= 0 && read(fd, line, sizeof line - 1) > 0 && !close(fd));
    dpf::Faults back;
    assert(dpf::parse_faults(line, back) && back.count == 2 && back.code[1] == 0x2458002F && !unlink(path));
    // as many as the list holds are all kept, and one more is refused: it would be cleared unseen
    dpf::Faults full;
    full.stamp_ms = 999999999999ULL;  // the longest line there is
    full.count = dpf::max_faults;
    for (unsigned i = 0; i < full.count; ++i) full.code[i] = 0xFFFFFF00u + i;
    char whole[dpf::faults_bytes];
    dpf::Faults copy;
    assert(dpf::format_faults(whole, sizeof whole, full) > 0 && dpf::parse_faults(whole, copy));
    assert(copy.code[dpf::max_faults - 1] == 0xFFFFFF00u + dpf::max_faults - 1);
    ++full.count;
    assert(!keepFaults(full, path) && access(path, F_OK));
    puts("the copy of the cleared codes passed");
}
