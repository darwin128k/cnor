/**
 * @file
 * @brief Implementation of dependency-ordered activation.
 *
 * Activation order is tracked in caller-provided storage.
 */

#include "cnor/module.h"
#include "cnor/boot.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Determine if a module identifier has been activated.
 * @param[in] session Valid session.
 * @param[in] id Identifier to find.
 * @return true if active, otherwise false.
 */
static lh_bool_t
module_started(const cnor_module_session_t *session, lh_u32_t id)
{
    lh_usize_t i;
    for (i = 0; i < session->count; ++i)
    {
        if (session->started[i]->id == id)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Determine if all required modules have started.
 * @param[in] session Valid session.
 * @param[in] module Valid descriptor.
 * @return true if all requirements are active, otherwise false.
 */
static lh_bool_t
dependencies_ready(const cnor_module_session_t *session, const cnor_module_t *module)
{
    lh_usize_t i;
    for (i = 0; i < module->requires_count; ++i)
    {
        if (!module_started(session, module->requires[i]))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

void
cnor_modules_stop(cnor_module_session_t *session)
{
    if (!session)
    {
        return;
    }
    while (session->count)
    {
        const cnor_module_t *module = session->started[--session->count];
        if (module->stop)
        {
            module->stop(module->context);
        }
        session->started[session->count] = lh_null;
    }
}

cnor_status_t
cnor_modules_start(cnor_module_session_t *session, const cnor_module_t *const *modules,
                   lh_usize_t count, const cnor_boot_info_t *boot)
{
    lh_usize_t i, j;
    if (!session || session->count || !cnor_boot_validate(boot) ||
        (count && (!modules || !session->started)))
    {
        return CNOR_INVALID;
    }
    if (count > session->capacity)
    {
        return CNOR_CAPACITY;
    }

    /* Validate identities and required dependencies before starting anything. */
    for (i = 0; i < count; ++i)
    {
        const cnor_module_t *m = modules[i];
        if (!m || m->version != CNOR_MODULE_VERSION || m->id == CNOR_MODULE_ID_INVALID ||
            !m->start || (m->requires_count && !m->requires))
        {
            return CNOR_INVALID;
        }
        for (j = 0; j < i; ++j)
        {
            if (modules[j]->id == m->id)
            {
                return CNOR_DUPLICATE;
            }
        }
    }
    for (i = 0; i < count; ++i)
    {
        const cnor_module_t *m = modules[i];
        for (j = 0; j < m->requires_count; ++j)
        {
            lh_usize_t k;
            for (k = 0; k < count; ++k)
            {
                if (modules[k]->id == m->requires[j])
                {
                    break;
                }
            }
            if (k == count || m->requires[j] == m->id)
            {
                return CNOR_DEPENDENCY;
            }
        }
    }

    while (session->count < count)
    {
        lh_usize_t before = session->count;
        for (i = 0; i < count; ++i)
        {
            const cnor_module_t *m = modules[i];
            if (module_started(session, m->id) || !dependencies_ready(session, m))
            {
                continue;
            }
            if (m->start(m->context, boot) != CNOR_OK)
            {
                cnor_modules_stop(session);
                return CNOR_START_FAILED;
            }
            session->started[session->count++] = m;
        }
        if (session->count == before)
        {
            cnor_modules_stop(session);
            return CNOR_DEPENDENCY;
        }
    }
    return CNOR_OK;
}
