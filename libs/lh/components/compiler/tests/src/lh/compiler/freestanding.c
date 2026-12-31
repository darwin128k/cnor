/**
 * @file
 * @brief Compile compiler contracts without standard include paths.
 */
#include "lh/compiler/type.h"
#include "lh/compiler/attribute/builtin.h"
#include "lh/compiler/attribute/force_inline.h"
#include "lh/compiler/attribute/noreturn.h"
#include "lh/compiler/attribute/sanitize.h"
#include "lh/compiler/attribute/static.h"
#include "lh/compiler/attribute/thread_local.h"
#include "lh/compiler/attribute/unused.h"

/**
 * @brief Verify standard compiler expression syntax without a runtime.
 * @param[in] value Arbitrary value.
 * @return Detected compiler family.
 */
int
lh_compiler_freestanding_probe(int value)
{
    LH_COMPILER_ATTRIBUTE_UNUSED(value);
    return LH_COMPILER_TYPE;
}
