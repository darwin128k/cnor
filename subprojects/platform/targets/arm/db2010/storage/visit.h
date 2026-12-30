/**
 * @file
 * @brief Callback borrowing a mounted card for one synchronous operation.
 */
#ifndef CNOR_DB2010_CARD_VISIT_H
#define CNOR_DB2010_CARD_VISIT_H

#include "cnor/vfs.h"
#include "cnor/types/boolean.h"

/**
 * @brief Visit the live card namespace; close every opened file before returning.
 * @param[in,out] context Trusted operation context.
 * @param[in,out] vfs Borrowed temporary mounted card namespace.
 * @return true on successful operation.
 */
typedef cnor_bool_t (*cnor_db2010_card_visit_fn_t)(void *context, cnor_vfs_t *vfs);

#endif /* CNOR_DB2010_CARD_VISIT_H */
