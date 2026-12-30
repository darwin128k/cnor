#include "targets/qemu/module/contracts.h"

/* Independently signed provider exports one exact version; no imports. */
.section .cnor.contracts,"a"
.long CNOR_QEMU_MODULE_BASE_ID
.long CNOR_QEMU_MODULE_SERVICE_VERSION
input_name:
.asciz CNOR_QEMU_MODULE_INPUT
.zero CNOR_QEMU_MODULE_NAME_BYTES - (. - input_name)
.section .note.GNU-stack,""
