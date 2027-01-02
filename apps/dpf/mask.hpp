// SPDX-License-Identifier: GPL-3.0-only
// two words carry one bit for each metric; the demand line keeps its old form while the high word is zero
#ifndef APPS_DPF_MASK_HPP
#define APPS_DPF_MASK_HPP
#include <stdint.h>

namespace dpf {
struct mask_t {
    uint64_t low, high;
    mask_t() : low(0), high(0) {}
    explicit mask_t(uint64_t lo) : low(lo), high(0) {}
    mask_t(uint64_t lo, uint64_t hi) : low(lo), high(hi) {}
    operator bool() const { return low || high; }
};
inline mask_t operator|(mask_t a, mask_t b) { return mask_t(a.low | b.low, a.high | b.high); }
inline mask_t operator&(mask_t a, mask_t b) { return mask_t(a.low & b.low, a.high & b.high); }
inline mask_t operator^(mask_t a, mask_t b) { return mask_t(a.low ^ b.low, a.high ^ b.high); }
inline mask_t operator~(mask_t a) { return mask_t(~a.low, ~a.high); }
inline bool operator==(mask_t a, mask_t b) { return a.low == b.low && a.high == b.high; }
inline bool operator!=(mask_t a, mask_t b) { return !(a == b); }
inline mask_t& operator|=(mask_t& a, mask_t b) { a.low |= b.low; a.high |= b.high; return a; }
inline mask_t& operator&=(mask_t& a, mask_t b) { a.low &= b.low; a.high &= b.high; return a; }
inline mask_t& operator^=(mask_t& a, mask_t b) { a.low ^= b.low; a.high ^= b.high; return a; }
inline mask_t shift(mask_t a, unsigned n) {
    if (n < 64) return mask_t(a.low << n, n ? (a.high << n) | (a.low >> (64 - n)) : a.high);
    if (n < 128) return mask_t(0, a.low << (n - 64));
    return mask_t();
}
inline mask_t lowest(mask_t a) {
    if (a.low) return mask_t(a.low & (~a.low + 1), 0);
    if (a.high) return mask_t(0, a.high & (~a.high + 1));
    return mask_t();
}
}
#endif
