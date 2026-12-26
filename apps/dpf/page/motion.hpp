// SPDX-License-Identifier: GPL-3.0-only
// what moves on each page: the image of the layer above the pictures for one beat of the page's refresh
#ifndef APPS_DPF_PAGE_MOTION_HPP
#define APPS_DPF_PAGE_MOTION_HPP
#include "apps/dpf/page/ids.hpp"
#include "apps/dpf/page/values.hpp"

namespace dpf_page {
// still without any reading and while the value that shows the part at work reads zero
inline bool runs(const Values& v, unsigned metric) { return v.link() && (!v.has(metric) || v.value(metric) > 0); }

// a rotating part shows its further phases one every two beats, or every three while it turns slowly
inline unsigned turning(unsigned first, unsigned beat, bool fast) {
    const unsigned phase = (beat / (fast ? 2 : 3)) % spin_phases;
    return phase ? first + phase - 1 : unsigned(charges);
}

// the first image of the charges is empty: nothing moves. the battery's filling is put there by its page
inline unsigned motion(const Values& v, unsigned page, unsigned beat) {
    using namespace dpf;
    const unsigned still = charges;
    if (page == engine_page)
        return runs(v, rpm) ? turning(engine_spin, beat, v.value(rpm) >= int(fast_rpm)) : still;
    if (page == turbo_page)
        return runs(v, air_mass) ? turning(turbo_spin, beat, v.value(turbo_speed) >= int(fast_krpm)) : still;
    return still;
}
}
#endif
