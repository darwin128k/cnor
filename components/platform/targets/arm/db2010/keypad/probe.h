/**
 * @file
 * @brief Independent DB2010 keypad service smoke probe.
 */
#ifndef CNOR_DB2010_KEYPAD_PROBE_H
#define CNOR_DB2010_KEYPAD_PROBE_H

#include "cnor/types/boolean.h"

/**
 * @brief Eight distinct host contact changes produce ten normalized events.
 */
#ifndef CNOR_DB2010_KEYPAD_PROBE_IRQS
#    define CNOR_DB2010_KEYPAD_PROBE_IRQS 8u

#endif /* CNOR_DB2010_KEYPAD_PROBE_IRQS */

/**
 * @brief Bind and consume a sequence of model-injected physical key transitions.
 * The external QMP test bounds the execution time.
 * @return true for the exact sequence and successful service teardown.
 */
cnor_bool_t
cnor_db2010_keypad_probe(void);

#endif /* CNOR_DB2010_KEYPAD_PROBE_H */
