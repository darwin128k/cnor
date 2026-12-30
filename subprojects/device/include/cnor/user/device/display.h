/**
 * @file
 * @brief Native display fill bridge with checked user data and bounded scratch space.
 */
#ifndef CNOR_USER_DEVICE_DISPLAY_H
#define CNOR_USER_DEVICE_DISPLAY_H

#include "cnor/user/service/invoke.h"
#include "cnor/user/memory.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Trusted per-process copy and scratch binding for one display grant.
 */
struct cnor_user_device_display
{
    /**
     * @brief Caller-owned private page set.
     */
    const cnor_process_pages_t *pages;
    /**
     * @brief Required checked native memory read operation.
     */
    cnor_user_read_fn_t read;
    /**
     * @brief Trusted memory backend context.
     */
    void *context;
    /**
     * @brief Borrowed kernel-owned pixel scratch storage.
     */
    cnor_uint8_t *scratch;
    /**
     * @brief Available scratch bytes, bounding the operation.
     */
    cnor_size_t capacity;
};
/**
 * @brief Alias for one trusted display operation binding.
 */
typedef struct cnor_user_device_display cnor_user_device_display_t;

/**
 * @brief Copy one small LE RGB565 solid fill request, then present it synchronously.
 * The request is five words, not a native pointer-bearing structure.
 * @param[in,out] context Trusted per-caller display binding.
 * @param[in] provider Leased cnor.display v1 interface.
 * @param[in] argument Untrusted user address of the fixed-size request.
 * @return Success or denial; invalid requests never invoke the display provider.
 */
cnor_syscall_result_t
cnor_user_device_fill(void *context, const void *provider, cnor_uint32_t argument);

#endif /* CNOR_USER_DEVICE_DISPLAY_H */
