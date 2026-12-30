/**
 * @file
 * @brief Register-only user service ABI, version one.
 */
#ifndef CNOR_USER_SERVICE_ABI_H
#define CNOR_USER_SERVICE_ABI_H

/**
 * @brief Open a kernel-assigned grant ID; second argument must be zero.
 */
#ifndef CNOR_USER_SERVICE_OPEN
#    define CNOR_USER_SERVICE_OPEN 0x100u

#endif /* CNOR_USER_SERVICE_OPEN */
/**
 * @brief Invoke the operation bound to a handle, with one scalar argument.
 */
#ifndef CNOR_USER_SERVICE_INVOKE
#    define CNOR_USER_SERVICE_INVOKE 0x101u

#endif /* CNOR_USER_SERVICE_INVOKE */
/**
 * @brief Close a handle; second argument must be zero.
 */
#ifndef CNOR_USER_SERVICE_CLOSE
#    define CNOR_USER_SERVICE_CLOSE 0x102u

#endif /* CNOR_USER_SERVICE_CLOSE */
/**
 * @brief Wait for readiness through a grant's optional wait operation.
 */
#ifndef CNOR_USER_SERVICE_WAIT
#    define CNOR_USER_SERVICE_WAIT 0x103u

#endif /* CNOR_USER_SERVICE_WAIT */
#if CNOR_USER_SERVICE_OPEN != 0x100u || CNOR_USER_SERVICE_INVOKE != 0x101u ||                      \
    CNOR_USER_SERVICE_CLOSE != 0x102u || CNOR_USER_SERVICE_WAIT != 0x103u
#    error "Incompatible version-one user service ABI"

#endif /* CNOR user service ABI constants */

#endif /* CNOR_USER_SERVICE_ABI_H */
