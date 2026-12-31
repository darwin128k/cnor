/**
 * @file
 * @brief Protected native module proof in an exclusive x86 address space.
 */
#ifndef CNOR_X86_MULTIBOOT_MODULE_H
#define CNOR_X86_MULTIBOOT_MODULE_H

#include "cnor/boot/info.h"
#include "cnor/types/boolean.h"

/**
 * @brief Stage, execute and unload a native module under supervisor write protection.
 * @param[in] boot Valid boot information.
 * @return true after a hardware write-protection fault and complete release.
 */
cnor_bool_t
cnor_qemu_x86_module_probe(const cnor_boot_info_t *boot);

#endif /* CNOR_X86_MULTIBOOT_MODULE_H */
