// SPDX-License-Identifier: GPL-3.0-only
// volatile records for the DPF page and the programs it starts
#ifndef APPS_DPF_RAM_FILES_H
#define APPS_DPF_RAM_FILES_H
#define RAM3_DPF_WANT "/fs/ram3/dpf-want"
#define RAM3_DPF_DID "/fs/ram3/dpf-did"
#define RAM3_DPF_DEMAND "/fs/ram3/dpf-demand"
#define RAM3_DPF_RECORD "/fs/ram3/dpf-record"
#define RAM3_DPF_LOCK "/fs/ram3/boost-and-torque-reader.lock"
#define RAM3_DPF_PAGE_LOG "/fs/ram3/dpf-page.log"
#define RAM3_DPF_READER_LOG "/fs/ram3/dpf-reader.log"
// written while HmiMain3D loads its apps, when /fs/ram3 may not be mounted yet; /dev/shmem always is
#define RAM3_DPF_LOADED "/dev/shmem/dpf-loaded"
#define RAM3_DPF_SURVEYED "/fs/ram3/dpf-surveyed"
#define RAM3_DPF_FAULTS "/fs/ram3/dpf-faults"
#define RAM3_DPF_CLEAR "/fs/ram3/dpf-clear"
#endif
