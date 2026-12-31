/**
 * @file
 * @brief Strict pointer-free module header and dependency decoding.
 */
#include "lh/math/align.h"
#include "lh/math/pow2.h"
#include "cnor/module/image/parse.h"
#include "cnor/module/image/format.h"
#include "cnor/module/descriptor.h"
#include "lh/text.h"
#include "cnor/module/runtime.h"
#include "lh/bit/endian.h"
#include "lh/memory/bytes.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_uint32_t
cnor_module_image_requirement(const cnor_module_image_view_t *view, lh_size_t index)
{
    return view && index < view->requires_count
               ? lh_bit_endian_read_le32(view->requires + index * sizeof(lh_uint32_t))
               : 0;
}

/**
 * @brief Validate one encoded name and its canonical zero padding.
 * @param[in] name Fixed-size readable name field.
 * @return true for a nonempty terminated canonical name.
 */
static lh_bool_t
valid_name(const lh_uint8_t *name)
{
    lh_size_t size = lh_text_terminated(name, CNOR_MODULE_IMAGE_CAP_NAME_BYTES);
    if (size <= 1u || lh_text_equal((const char *)name, CNOR_MODULE_RUNTIME_CONTRACT))
    {
        return LH_FALSE;
    }
    return lh_memory_bytes_is_zero(name + size, CNOR_MODULE_IMAGE_CAP_NAME_BYTES - size);
}

/**
 * @brief Validate record identities, versions and duplicate keys.
 * @param[in] records Borrowed complete capability array.
 * @param[in] imports Number of import records.
 * @param[in] exports Number of export records.
 * @param[in] id Module identity.
 * @return true for a canonical manifest.
 */
static lh_bool_t
valid_records(const lh_uint8_t *records, lh_size_t imports, lh_size_t exports, lh_uint32_t id)
{
    for (lh_size_t i = 0; i < imports + exports; ++i)
    {
        const lh_uint8_t *record = records + i * CNOR_MODULE_IMAGE_CAP_BYTES;
        lh_uint32_t provider = lh_bit_endian_read_le32(record);
        lh_uint32_t version =
            lh_bit_endian_read_le32(record + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET);
        const lh_uint8_t *name = record + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET;
        if (!provider || !version || !valid_name(name) ||
            (i < imports ? provider == id : provider != id))
        {
            return LH_FALSE;
        }
        for (lh_size_t j = 0; j < i; ++j)
        {
            const lh_uint8_t *prior = records + j * CNOR_MODULE_IMAGE_CAP_BYTES;
            if (lh_bit_endian_read_le32(prior) == provider &&
                lh_bit_endian_read_le32(prior + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET) == version &&
                lh_text_equal((const char *)(prior + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET),
                              (const char *)name))
            {
                return LH_FALSE;
            }
        }
    }
    return LH_TRUE;
}

lh_bool_t
cnor_module_image_parse(const lh_uint8_t *bytes, lh_size_t size, lh_uint32_t machine,
                        lh_uint32_t alignment, cnor_module_image_view_t *view)
{
    if (!bytes || !view || size < CNOR_MODULE_IMAGE_HEADER_BYTES || !machine ||
        !lh_math_pow2_is_u32(alignment) ||
        lh_bit_endian_read_le32(bytes) != CNOR_MODULE_IMAGE_MAGIC ||
        lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_ABI_OFFSET) != CNOR_MODULE_VERSION ||
        lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_MACHINE_OFFSET) != machine)
    {
        return LH_FALSE;
    }
    lh_uint32_t format = lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_FORMAT_OFFSET);
    lh_size_t header = CNOR_MODULE_IMAGE_HEADER_BYTES;
    lh_size_t imports = 0;
    lh_size_t exports = 0;
    if (format == CNOR_MODULE_IMAGE_BOUND_FORMAT)
    {
        header = CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES;
        if (size < header)
        {
            return LH_FALSE;
        }
        lh_uint32_t import_count =
            lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_IMPORT_COUNT_OFFSET);
        lh_uint32_t export_count =
            lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_EXPORT_COUNT_OFFSET);
        if (import_count > CNOR_MODULE_BINDING_MAX || export_count > CNOR_MODULE_BINDING_MAX)
        {
            return LH_FALSE;
        }
        imports = (lh_size_t)import_count;
        exports = (lh_size_t)export_count;
    }
    else if (format != CNOR_MODULE_IMAGE_FORMAT)
    {
        return LH_FALSE;
    }
    lh_uint32_t id = lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_ID_OFFSET);
    lh_uint32_t count = lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_REQUIRES_OFFSET);
    lh_uint32_t length = lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_PAYLOAD_OFFSET);
    lh_uint32_t start = lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_START_OFFSET);
    lh_uint32_t stop = lh_bit_endian_read_le32(bytes + CNOR_MODULE_IMAGE_STOP_OFFSET);
    if (!id || count > CNOR_MODULE_IMAGE_MAX_REQUIRES ||
        count > (size - header) / sizeof(lh_uint32_t))
    {
        return LH_FALSE;
    }
    lh_size_t head = header + count * sizeof(lh_uint32_t);
    const lh_uint8_t *records = bytes + head;
    if (imports + exports > (size - head) / CNOR_MODULE_IMAGE_CAP_BYTES ||
        !valid_records(records, imports, exports, id))
    {
        return LH_FALSE;
    }
    head += (imports + exports) * CNOR_MODULE_IMAGE_CAP_BYTES;
    if (!length || length != size - head || start >= length ||
        !lh_math_align_is_u64(start, alignment) ||
        (stop != CNOR_MODULE_IMAGE_NO_STOP &&
         (stop >= length || !lh_math_align_is_u64(stop, alignment) || stop == start)))
    {
        return LH_FALSE;
    }
    const lh_uint8_t *
        requires
    = bytes + header;
    for (lh_uint32_t i = 0; i < count; ++i)
    {
        lh_uint32_t required = lh_bit_endian_read_le32(requires + i * sizeof(lh_uint32_t));
        if (!required || required == id)
        {
            return LH_FALSE;
        }
        for (lh_uint32_t j = 0; j < i; ++j)
        {
            if (lh_bit_endian_read_le32(requires + j * sizeof(lh_uint32_t)) == required)
            {
                return LH_FALSE;
            }
        }
    }
    view->id = id;
    view->format = format;
    view->capabilities = records;
    view->import_count = imports;
    view->export_count = exports;
    view->
        requires
    =
        requires;
    view->requires_count = count;
    view->payload = bytes + head;
    view->payload_size = length;
    view->start = start;
    view->stop = stop;
    return LH_TRUE;
}

lh_bool_t
cnor_module_image_matches(const cnor_module_image_view_t *view,
                          const cnor_module_bindings_t *bindings)
{
    if (!view)
    {
        return LH_FALSE;
    }
    if (view->format == CNOR_MODULE_IMAGE_FORMAT)
    {
        return !bindings;
    }
    if (view->format != CNOR_MODULE_IMAGE_BOUND_FORMAT || !bindings ||
        bindings->import_count != view->import_count ||
        bindings->export_count != view->export_count ||
        (bindings->import_count && (!bindings->imports || !bindings->interfaces)) ||
        (bindings->export_count && !bindings->exports))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < view->import_count + view->export_count; ++i)
    {
        const lh_uint8_t *record = view->capabilities + i * CNOR_MODULE_IMAGE_CAP_BYTES;
        const char *contract;
        lh_uint32_t provider;
        lh_uint32_t version;
        if (i < view->import_count)
        {
            const cnor_module_import_t *import = &bindings->imports[i];
            provider = import->provider;
            version = import->version;
            contract = import->contract;
        }
        else
        {
            const cnor_service_capability_t *exported = &bindings->exports[i - view->import_count];
            provider = view->id;
            version = exported->version;
            contract = exported->contract;
        }
        if (!contract || lh_bit_endian_read_le32(record) != provider ||
            lh_bit_endian_read_le32(record + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET) != version ||
            !lh_text_equal((const char *)(record + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET), contract))
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}
