#ifndef CNOR_MODULE_STATUS_H
#define CNOR_MODULE_STATUS_H

enum cnor_status {
    CNOR_OK = 0,
    CNOR_INVALID = -1,
    CNOR_DUPLICATE = -2,
    CNOR_DEPENDENCY = -3,
    CNOR_START_FAILED = -4,
    CNOR_CAPACITY = -5
};
typedef enum cnor_status cnor_status_t;

#endif
