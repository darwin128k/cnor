/**
 * @file
 * @brief One scheduler-owned registration slot.
 */
#ifndef CNOR_TASK_SLOT_H
#define CNOR_TASK_SLOT_H

#include "cnor/task/resume.h"
#include "cnor/task/status.h"
#include "cnor/event/state.h"

/**
 * @brief Registered task execution binding.
 *
 * Fields are written by the scheduler. The caller may inspect status when idle.
 */
struct cnor_task_slot
{
    /**
     * @brief Required execution callback.
     */
    cnor_task_resume_fn_t resume;
    /**
     * @brief Borrowed execution state.
     */
    void *context;
    /**
     * @brief Current lifecycle status.
     */
    cnor_task_status_t status;
    /**
     * @brief Borrowed event while waiting, otherwise NULL.
     */
    cnor_event_t *event;
};
/**
 * @brief Alias for a registered task slot.
 */
typedef struct cnor_task_slot cnor_task_slot_t;

#endif /* CNOR_TASK_SLOT_H */
