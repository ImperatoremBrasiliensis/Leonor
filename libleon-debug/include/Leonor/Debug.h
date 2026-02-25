#pragma once

/* STD */
#include <stdint.h>

typedef enum: uint8_t {
	leonDebug_NO_EXCEPTION,
	leonDebug_UNKNOWN_EXCEPTION = 255
} leonDebug_Exception;

leonDebug_Exception leonDebug_getError(uint8_t target);

bool leonDebug_isEnabled();

bool leonDebug_setEnabled(bool value);