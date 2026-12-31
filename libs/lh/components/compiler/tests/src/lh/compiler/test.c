/**
 * @file
 * @brief Verify native compiler detection and supported declaration spellings.
 */
#include "lh/compiler/type.h"
#include "lh/compiler/attribute/builtin.h"
#include "lh/compiler/attribute/force_inline.h"
#include "lh/compiler/attribute/noreturn.h"
#include "lh/compiler/attribute/sanitize.h"
#include "lh/compiler/attribute/static.h"
#include "lh/compiler/attribute/thread_local.h"
#include "lh/compiler/attribute/unused.h"

#if defined(__clang__)
#    if LH_COMPILER_TYPE != LH_COMPILER_TYPE_CLANG || !LH_COMPILER_TYPE_IS_GCC_LIKE
#        error "Clang compiler detection failed"

#    endif /* LH_COMPILER_TYPE != LH_COMPILER_TYPE_CLANG || !LH_COMPILER_TYPE_IS_GCC_LIKE */

#elif defined(_MSC_VER)
#    if LH_COMPILER_TYPE != LH_COMPILER_TYPE_MSVC || LH_COMPILER_TYPE_IS_GCC_LIKE
#        error "MSVC compiler detection failed"

#    endif /* LH_COMPILER_TYPE != LH_COMPILER_TYPE_MSVC || LH_COMPILER_TYPE_IS_GCC_LIKE */

#elif defined(__GNUC__)
#    if LH_COMPILER_TYPE != LH_COMPILER_TYPE_GCC || !LH_COMPILER_TYPE_IS_GCC_LIKE
#        error "GCC compiler detection failed"

#    endif /* LH_COMPILER_TYPE != LH_COMPILER_TYPE_GCC || !LH_COMPILER_TYPE_IS_GCC_LIKE */

#else
#    if LH_COMPILER_TYPE != LH_COMPILER_TYPE_UNKNOWN || LH_COMPILER_TYPE_IS_GCC_LIKE
#        error "Unknown compiler detection failed"

#    endif /* LH_COMPILER_TYPE != LH_COMPILER_TYPE_UNKNOWN || LH_COMPILER_TYPE_IS_GCC_LIKE */

#endif /* defined(__clang__) */

#if LH_COMPILER_TYPE != LH_COMPILER_TYPE_UNKNOWN
#    if !defined(LH_COMPILER_ATTRIBUTE_NORETURN) ||                                                \
        !defined(LH_COMPILER_ATTRIBUTE_FORCE_INLINE) || !defined(LH_COMPILER_ATTRIBUTE_BUILTIN) || \
        !defined(LH_COMPILER_ATTRIBUTE_THREAD_LOCAL)
#        error "Recognized compiler is missing its native declarations"

#    endif /* Missing native declarations */

#endif /* LH_COMPILER_TYPE != LH_COMPILER_TYPE_UNKNOWN */

#ifdef LH_COMPILER_ATTRIBUTE_FORCE_INLINE
/**
 * @brief Exercise a native internal-linkage inline definition.
 * @param[in] value Value to return unchanged.
 * @return Input value.
 */
LH_COMPILER_ATTRIBUTE_FORCE_INLINE int
lh_compiler_test_inline(int value)
{
    return value;
}

#endif /* LH_COMPILER_ATTRIBUTE_FORCE_INLINE */

#ifdef LH_COMPILER_ATTRIBUTE_NORETURN
/**
 * @brief Exercise a non-returning function declaration without invoking it.
 */
LH_COMPILER_ATTRIBUTE_NORETURN static void
lh_compiler_test_stop(void)
{
    for (;;)
    {
    }
}

#endif /* LH_COMPILER_ATTRIBUTE_NORETURN */

#ifdef LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS
/**
 * @brief Exercise the native sanitizer annotation without unsafe memory access.
 * @return Zero.
 */
LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS static int
lh_compiler_test_sanitize(void)
{
    return 0;
}

#endif /* LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS */

#ifdef LH_COMPILER_ATTRIBUTE_THREAD_LOCAL
/**
 * @brief Hosted thread-local storage probe.
 */
static LH_COMPILER_ATTRIBUTE_THREAD_LOCAL int lh_compiler_test_tls;

#endif /* LH_COMPILER_ATTRIBUTE_THREAD_LOCAL */

/**
 * @brief Verify expression evaluation and declared native capabilities.
 * @retval 0 All checks passed.
 * @retval 1 A compiler contract failed.
 */
int
main(void)
{
    LH_COMPILER_ATTRIBUTE_STATIC int value;
    LH_COMPILER_ATTRIBUTE_UNUSED(++value);
    if (value != 1)
    {
        return 1;
    }
#ifdef LH_COMPILER_ATTRIBUTE_FORCE_INLINE
    if (lh_compiler_test_inline(value) != value)
    {
        return 1;
    }

#endif /* LH_COMPILER_ATTRIBUTE_FORCE_INLINE */

#ifdef LH_COMPILER_ATTRIBUTE_NORETURN
    LH_COMPILER_ATTRIBUTE_UNUSED(&lh_compiler_test_stop);

#endif /* LH_COMPILER_ATTRIBUTE_NORETURN */

#ifdef LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS
    if (lh_compiler_test_sanitize() != 0)
    {
        return 1;
    }

#endif /* LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS */

#ifdef LH_COMPILER_ATTRIBUTE_THREAD_LOCAL
    lh_compiler_test_tls = value;
    if (lh_compiler_test_tls != value)
    {
        return 1;
    }

#endif /* LH_COMPILER_ATTRIBUTE_THREAD_LOCAL */

    return 0;
}
