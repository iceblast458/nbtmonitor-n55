// SPDX-License-Identifier: GPL-3.0-only
// Concise French short texts for the fault codes of the MEVD172Y engine control unit
#ifndef APPS_DPF_PAGE_FAULT_NAMES_HPP
#define APPS_DPF_PAGE_FAULT_NAMES_HPP

namespace dpf_page {
struct FaultName {
    unsigned long code;  // the three bytes of a code as the unit sends them
    const char* text;
};
static const FaultName fault_names[] = {
#include "apps/dpf/page/fault_names_00.inc"
#include "apps/dpf/page/fault_names_01.inc"
#include "apps/dpf/page/fault_names_02.inc"
#include "apps/dpf/page/fault_names_03.inc"
#include "apps/dpf/page/fault_names_04.inc"
#include "apps/dpf/page/fault_names_05.inc"
#include "apps/dpf/page/fault_names_06.inc"
#include "apps/dpf/page/fault_names_07.inc"
#include "apps/dpf/page/fault_names_08.inc"
#include "apps/dpf/page/fault_names_09.inc"
};

inline const char* fault_name(unsigned long code) {
    unsigned first = 0, last = sizeof fault_names / sizeof *fault_names;
    while (first < last) {
        const unsigned middle = (first + last) / 2;
        if (fault_names[middle].code < code) first = middle + 1;
        else if (fault_names[middle].code > code) last = middle;
        else return fault_names[middle].text;
    }
    return "Pas de libellé court pour ce code";
}
}
#endif
