/**
 * @file
 * @brief Module stop callback type.
 *
 * The callback releases resources of a previously started module.
 */

#ifndef CNOR_MODULE_STOP_CALLBACK_H
#define CNOR_MODULE_STOP_CALLBACK_H

/**
 * @brief Stop a previously started module.
 * Stop must finish synchronously: detach and drain any module-owned asynchronous
 * work and callback registrations before returning. External consumers retain
 * lifetime leases until their own references have been withdrawn.
 * @param[in,out] context Borrowed module context; nullability is defined by the module.
 */
typedef void (*cnor_module_stop_fn_t)(void *context);

#endif /* CNOR_MODULE_STOP_CALLBACK_H */
