/**
 * @file
 * @brief Common compile-time configuration.
 *
 * Contains no subsystem includes. A build may provide configuration macros
 * before including this header; otherwise documented defaults apply.
 */

#ifndef CNOR_CONFIG_H
#define CNOR_CONFIG_H

/**
 * @brief Unknown or unreported C standard version.
 */
#ifndef CNOR_CONFIG_C_STANDARD_UNKNOWN
#    define CNOR_CONFIG_C_STANDARD_UNKNOWN 0L

#endif /* CNOR_CONFIG_C_STANDARD_UNKNOWN */

/**
 * @brief ISO C99 standard version value used by the preprocessor.
 */
#ifndef CNOR_CONFIG_C99_STANDARD
#    define CNOR_CONFIG_C99_STANDARD 199901L

#endif /* CNOR_CONFIG_C99_STANDARD */

/**
 * @brief C standard version reported by the compiler or supplied by the build.
 *
 * Falls back to unknown on compilers that do not report __STDC_VERSION__.
 * An unknown version does not prove C99 compliance; the source must compile.
 */
#ifndef CNOR_CONFIG_C_STANDARD
#    ifdef __STDC_VERSION__
#        define CNOR_CONFIG_C_STANDARD __STDC_VERSION__
#    else
#        define CNOR_CONFIG_C_STANDARD CNOR_CONFIG_C_STANDARD_UNKNOWN

#    endif /* __STDC_VERSION__ */

#endif /* CNOR_CONFIG_C_STANDARD */

#if CNOR_CONFIG_C_STANDARD != CNOR_CONFIG_C_STANDARD_UNKNOWN &&                                    \
    CNOR_CONFIG_C_STANDARD < CNOR_CONFIG_C99_STANDARD
#    error "CNOR requires ISO C99 or later"

#endif /* CNOR C standard configuration */

#endif /* CNOR_CONFIG_H */
