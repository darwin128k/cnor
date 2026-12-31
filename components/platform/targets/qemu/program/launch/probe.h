/**
 * @file
 * @brief Shared native proof that a program can run other programs.
 */
#ifndef CNOR_QEMU_PROGRAM_LAUNCH_PROBE_H
#define CNOR_QEMU_PROGRAM_LAUNCH_PROBE_H

#include "targets/qemu/program/native.h"
#include "cnor/memory/physical.h"
#include "lh/core/bool.h"

/**
 * @brief Start one program from a filesystem and let it run others in the second root.
 * @param[in,out] physical Initialized allocator.
 * @param[in] native Board operations and two inactive roots: one for the first
 * program and one for its children.
 * @return true on the expected results, full cleanup and reusable frames.
 */
lh_bool_t
cnor_qemu_program_launch_probe(cnor_physical_t *physical, const cnor_qemu_program_native_t *native);

#endif /* CNOR_QEMU_PROGRAM_LAUNCH_PROBE_H */
