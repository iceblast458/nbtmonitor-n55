// SPDX-License-Identifier: GPL-3.0-only
// units beside the engine's: each rests when unanswered, and a gearbox reply fills five readings
#ifndef APPS_DPF_READER_REST_HPP
#define APPS_DPF_READER_REST_HPP
#include "apps/dpf/reader/samples.hpp"

namespace dpf_reader {
// a car without the unit, or a unit that stays silent, does not slow the other values down
class Rest {
public:
    Rest() : pause_ms_(0), errors_(0) {}

    // the wanted metrics, without the unit's while it rests
    dpf::mask_t rested(dpf::mask_t mask, dpf::mask_t unit, long long now_ms) const {
        return now_ms < pause_ms_ ? mask & ~unit : mask;
    }
    void answered() { errors_ = 0; }
    void unanswered(long long now_ms) {
        if (++errors_ < kTyreTries) return;
        errors_ = 0;
        pause_ms_ = now_ms + kTyrePauseMs;
    }

private:
    long long pause_ms_;
    unsigned errors_;
};

// first is the reading of clutch A, the other four follow it
inline void store_clutches(Samples& out, unsigned first, const Reading& reading, long long reply_ms) {
    for (unsigned i = 0; i < 5; ++i) {
        out.at[first + i].stamp_ms = (uint64_t)reply_ms;
        out.at[first + i].value = reading.clutch[i];
    }
}

}
#endif
