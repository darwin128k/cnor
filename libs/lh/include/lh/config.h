/**
 * @file
 * @brief Common compile-time configuration.
 *
 * Contains no subsystem includes. A build may provide configuration macros
 * before including this header; otherwise documented defaults apply.
 */

#ifndef LH_CONFIG_H
#define LH_CONFIG_H

/**
 * @brief Unknown or unreported C standard version.
 */
#ifndef LH_CONFIG_C_STANDARD_UNKNOWN
#    define LH_CONFIG_C_STANDARD_UNKNOWN 0L

#endif /* LH_CONFIG_C_STANDARD_UNKNOWN */

/**
 * @brief ISO C99 standard version value used by the preprocessor.
 */
#ifndef LH_CONFIG_C99_STANDARD
#    define LH_CONFIG_C99_STANDARD 199901L

#endif /* LH_CONFIG_C99_STANDARD */

/**
 * @brief C standard version reported by the compiler or supplied by the build.
 *
 * Falls back to unknown on compilers that do not report __STDC_VERSION__.
 * An unknown version does not prove C99 compliance; the source must compile.
 */
#ifndef LH_CONFIG_C_STANDARD
#    ifdef __STDC_VERSION__
#        define LH_CONFIG_C_STANDARD __STDC_VERSION__
#    else
#        define LH_CONFIG_C_STANDARD LH_CONFIG_C_STANDARD_UNKNOWN

#    endif /* __STDC_VERSION__ */

#endif /* LH_CONFIG_C_STANDARD */

#if LH_CONFIG_C_STANDARD != LH_CONFIG_C_STANDARD_UNKNOWN &&                                        \
    LH_CONFIG_C_STANDARD < LH_CONFIG_C99_STANDARD
#    error "LH requires ISO C99 or later"

#endif /* LH C standard configuration */

#endif /* LH_CONFIG_H */
