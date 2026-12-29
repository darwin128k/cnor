#ifndef CNOR_BOOT_MEMORY_RANGE_H
#define CNOR_BOOT_MEMORY_RANGE_H

#include <stdint.h>
#include "cnor/boot/memory/kind.h"

struct cnor_memory_range {
    uint64_t base;
    uint64_t size;
    cnor_memory_kind_t kind;
};
typedef struct cnor_memory_range cnor_memory_range_t;

#endif
