/**
 * @file
 * @brief Strict pointer-free module header and dependency decoding.
 */
#include "cnor/module/image/parse.h"
#include "cnor/module/image/format.h"
#include "cnor/module/descriptor.h"
#include "cnor/text.h"
#include "cnor/module/runtime.h"
#include "cnor/binary.h"
#include "cnor/memory/bytes.h"

uint32_t
cnor_module_image_requirement(const cnor_module_image_view_t *view, size_t index)
{
    return view && index < view->requires_count
               ? cnor_binary_read_le32(view->requires + index * sizeof(uint32_t))
               : 0;
}

/**
 * @brief Validate one encoded name and its canonical zero padding.
 * @param[in] name Fixed-size readable name field.
 * @return true for a nonempty terminated canonical name.
 */
static bool
valid_name(const uint8_t *name)
{
    size_t size = cnor_text_terminated(name, CNOR_MODULE_IMAGE_CAP_NAME_BYTES);
    if (size <= 1u || cnor_text_equal((const char *)name, CNOR_MODULE_RUNTIME_CONTRACT))
    {
        return false;
    }
    return cnor_memory_bytes_is_zero(name + size, CNOR_MODULE_IMAGE_CAP_NAME_BYTES - size);
}

/**
 * @brief Validate record identities, versions and duplicate keys.
 * @param[in] records Borrowed complete capability array.
 * @param[in] imports Number of import records.
 * @param[in] exports Number of export records.
 * @param[in] id Module identity.
 * @return true for a canonical manifest.
 */
static bool
valid_records(const uint8_t *records, size_t imports, size_t exports, uint32_t id)
{
    for (size_t i = 0; i < imports + exports; ++i)
    {
        const uint8_t *record = records + i * CNOR_MODULE_IMAGE_CAP_BYTES;
        uint32_t provider = cnor_binary_read_le32(record);
        uint32_t version = cnor_binary_read_le32(record + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET);
        const uint8_t *name = record + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET;
        if (!provider || !version || !valid_name(name) ||
            (i < imports ? provider == id : provider != id))
        {
            return false;
        }
        for (size_t j = 0; j < i; ++j)
        {
            const uint8_t *prior = records + j * CNOR_MODULE_IMAGE_CAP_BYTES;
            if (cnor_binary_read_le32(prior) == provider &&
                cnor_binary_read_le32(prior + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET) == version &&
                cnor_text_equal((const char *)(prior + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET),
                                (const char *)name))
            {
                return false;
            }
        }
    }
    return true;
}

bool
cnor_module_image_parse(const uint8_t *bytes, size_t size, uint32_t machine, uint32_t alignment,
                        cnor_module_image_view_t *view)
{
    if (!bytes || !view || size < CNOR_MODULE_IMAGE_HEADER_BYTES || !machine || !alignment ||
        (alignment & (alignment - 1u)) || cnor_binary_read_le32(bytes) != CNOR_MODULE_IMAGE_MAGIC ||
        cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_ABI_OFFSET) != CNOR_MODULE_VERSION ||
        cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_MACHINE_OFFSET) != machine)
    {
        return false;
    }
    uint32_t format = cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_FORMAT_OFFSET);
    size_t header = CNOR_MODULE_IMAGE_HEADER_BYTES;
    size_t imports = 0;
    size_t exports = 0;
    if (format == CNOR_MODULE_IMAGE_BOUND_FORMAT)
    {
        header = CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES;
        if (size < header)
        {
            return false;
        }
        uint32_t import_count =
            cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_IMPORT_COUNT_OFFSET);
        uint32_t export_count =
            cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_EXPORT_COUNT_OFFSET);
        if (import_count > CNOR_MODULE_BINDING_MAX || export_count > CNOR_MODULE_BINDING_MAX)
        {
            return false;
        }
        imports = (size_t)import_count;
        exports = (size_t)export_count;
    }
    else if (format != CNOR_MODULE_IMAGE_FORMAT)
    {
        return false;
    }
    uint32_t id = cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_ID_OFFSET);
    uint32_t count = cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_REQUIRES_OFFSET);
    uint32_t length = cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_PAYLOAD_OFFSET);
    uint32_t start = cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_START_OFFSET);
    uint32_t stop = cnor_binary_read_le32(bytes + CNOR_MODULE_IMAGE_STOP_OFFSET);
    if (!id || count > CNOR_MODULE_IMAGE_MAX_REQUIRES || count > (size - header) / sizeof(uint32_t))
    {
        return false;
    }
    size_t head = header + count * sizeof(uint32_t);
    const uint8_t *records = bytes + head;
    if (imports + exports > (size - head) / CNOR_MODULE_IMAGE_CAP_BYTES ||
        !valid_records(records, imports, exports, id))
    {
        return false;
    }
    head += (imports + exports) * CNOR_MODULE_IMAGE_CAP_BYTES;
    if (!length || length != size - head || start >= length || (start & (alignment - 1u)) ||
        (stop != CNOR_MODULE_IMAGE_NO_STOP &&
         (stop >= length || (stop & (alignment - 1u)) || stop == start)))
    {
        return false;
    }
    const uint8_t *
        requires
    = bytes + header;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t required = cnor_binary_read_le32(requires + i * sizeof(uint32_t));
        if (!required || required == id)
        {
            return false;
        }
        for (uint32_t j = 0; j < i; ++j)
        {
            if (cnor_binary_read_le32(requires + j * sizeof(uint32_t)) == required)
            {
                return false;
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
    return true;
}

bool
cnor_module_image_matches(const cnor_module_image_view_t *view,
                          const cnor_module_bindings_t *bindings)
{
    if (!view)
    {
        return false;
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
        return false;
    }
    for (size_t i = 0; i < view->import_count + view->export_count; ++i)
    {
        const uint8_t *record = view->capabilities + i * CNOR_MODULE_IMAGE_CAP_BYTES;
        const char *contract;
        uint32_t provider;
        uint32_t version;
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
        if (!contract || cnor_binary_read_le32(record) != provider ||
            cnor_binary_read_le32(record + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET) != version ||
            !cnor_text_equal((const char *)(record + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET), contract))
        {
            return false;
        }
    }
    return true;
}
