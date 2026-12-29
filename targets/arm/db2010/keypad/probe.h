/**
 * @file
 * @brief Independent DB2010 keypad service smoke probe.
 */
#ifndef CNOR_DB2010_KEYPAD_PROBE_H
#define CNOR_DB2010_KEYPAD_PROBE_H
#include <stdbool.h>

/**
 * @brief Bind and consume a sequence of model-injected physical key transitions.
 * The external QMP test bounds the execution time.
 * @return true for the exact sequence and successful service teardown.
 */
bool
cnor_db2010_keypad_probe(void);
#endif
