#ifndef CNOR_BOOT_MEMORY_KIND_H
#define CNOR_BOOT_MEMORY_KIND_H

enum cnor_memory_kind {
    CNOR_MEMORY_AVAILABLE = 1,
    CNOR_MEMORY_RESERVED,
    CNOR_MEMORY_DEVICE
};
typedef enum cnor_memory_kind cnor_memory_kind_t;

#endif
