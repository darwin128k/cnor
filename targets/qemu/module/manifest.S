#include "targets/qemu/module/contracts.h"

/* Stable pointer-free import and export records shared with the C fixture. */
.section .cnor.contracts,"a"
.long CNOR_QEMU_MODULE_BASE_ID
.long CNOR_QEMU_MODULE_SERVICE_VERSION
input_name:
.asciz CNOR_QEMU_MODULE_INPUT
.zero CNOR_QEMU_MODULE_NAME_BYTES - (. - input_name)
.long CNOR_QEMU_MODULE_DYNAMIC_ID
.long CNOR_QEMU_MODULE_SERVICE_VERSION
result_name:
.asciz CNOR_QEMU_MODULE_RESULT
.zero CNOR_QEMU_MODULE_NAME_BYTES - (. - result_name)

.long CNOR_QEMU_MODULE_DYNAMIC_ID
.long CNOR_QEMU_MODULE_SERVICE_VERSION
driver_name:
.asciz CNOR_QEMU_MODULE_DRIVER
.zero CNOR_QEMU_MODULE_NAME_BYTES - (. - driver_name)

.section .note.GNU-stack,""
