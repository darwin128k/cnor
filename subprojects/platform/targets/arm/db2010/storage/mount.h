/**
 * @file
 * @brief Compose the existing DB2010 card service, partition and FAT32 mount.
 */
#ifndef CNOR_DB2010_CARD_MOUNT_H
#define CNOR_DB2010_CARD_MOUNT_H

#include "targets/arm/db2010/storage/visit.h"
#include "cnor/types/boolean.h"

/**
 * @brief Bind and mount the card for a synchronous visitor, then release all storage.
 * The visitor must not retain native file or VFS pointers after return.
 * @param[in] visit Required callback.
 * @param[in,out] context Trusted visitor state.
 * @return true on successful visit, unmount and card power release.
 */
cnor_bool_t
cnor_db2010_card_visit(cnor_db2010_card_visit_fn_t visit, void *context);

#endif /* CNOR_DB2010_CARD_MOUNT_H */
