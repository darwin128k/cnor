#include "cnor/module.h"

static int module_started(const struct cnor_module_session *session, uint32_t id)
{
    size_t i;
    for (i = 0; i < session->count; ++i)
        if (session->started[i]->id == id)
            return 1;
    return 0;
}

static int dependencies_ready(const struct cnor_module_session *session,
                              const struct cnor_module *module)
{
    size_t i;
    for (i = 0; i < module->requires_count; ++i)
        if (!module_started(session, module->requires[i]))
            return 0;
    return 1;
}

void cnor_modules_stop(struct cnor_module_session *session)
{
    if (!session)
        return;
    while (session->count) {
        const struct cnor_module *module = session->started[--session->count];
        if (module->stop)
            module->stop(module->context);
        session->started[session->count] = NULL;
    }
}

int cnor_modules_start(struct cnor_module_session *session,
                       const struct cnor_module *const *modules,
                       size_t count, const struct cnor_boot_info *boot)
{
    size_t i, j;
    if (!session || session->count || !cnor_boot_validate(boot) ||
        (count && (!modules || !session->started)))
        return CNOR_INVALID;
    if (count > session->capacity)
        return CNOR_CAPACITY;

    /* Validate identities and required dependencies before starting anything. */
    for (i = 0; i < count; ++i) {
        const struct cnor_module *m = modules[i];
        if (!m || m->version != CNOR_MODULE_VERSION || !m->id ||
            !m->start || (m->requires_count && !m->requires))
            return CNOR_INVALID;
        for (j = 0; j < i; ++j)
            if (modules[j]->id == m->id)
                return CNOR_DUPLICATE;
    }
    for (i = 0; i < count; ++i) {
        const struct cnor_module *m = modules[i];
        for (j = 0; j < m->requires_count; ++j) {
            size_t k;
            for (k = 0; k < count; ++k)
                if (modules[k]->id == m->requires[j])
                    break;
            if (k == count || m->requires[j] == m->id)
                return CNOR_DEPENDENCY;
        }
    }

    while (session->count < count) {
        size_t before = session->count;
        for (i = 0; i < count; ++i) {
            const struct cnor_module *m = modules[i];
            if (module_started(session, m->id) || !dependencies_ready(session, m))
                continue;
            if (m->start(m->context, boot) != CNOR_OK) {
                cnor_modules_stop(session);
                return CNOR_START_FAILED;
            }
            session->started[session->count++] = m;
        }
        if (session->count == before) {
            cnor_modules_stop(session);
            return CNOR_DEPENDENCY;
        }
    }
    return CNOR_OK;
}
