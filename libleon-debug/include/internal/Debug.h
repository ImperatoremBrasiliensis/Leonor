#pragma once

#include <Leonor/Debug.h>

/* STD */
#include <stdint.h>

#define leonDebug_FATAL 0b00001
#define leonDebug_INFOR 0b00010
#define leonDebug_DEBUG 0b00100
#define leonDebug_WARNG 0b01000
#define leonDebug_ERROR 0b10000

[[gnu::format(printf, 2, 3)]]
bool leonDebug_print(uint8_t type, const char* message, ...);
// leonDebug_print() macros.
#define leonDebug_D(message, ...) leonDebug_print(leonDebug_INFOR, message, __VA_ARGS__)
#define leonDebug_I(message, ...) leonDebug_print(leonDebug_INFOR, message, __VA_ARGS__)
#define leonDebug_W(message, ...) leonDebug_print(leonDebug_INFOR, message, __VA_ARGS__)
#define leonDebug_E(message, ...) leonDebug_print(leonDebug_INFOR, message, __VA_ARGS__)
// Fatal macros.
#define leonDebug_FATAL_I(message, ...) leonDebug_print(leonDebug_INFOR|leonDebug_FATAL, message, __VA_ARGS__)
#define leonDebug_FATAL_D(message, ...) leonDebug_print(leonDebug_INFOR|leonDebug_FATAL, message, __VA_ARGS__)
#define leonDebug_FATAL_W(message, ...) leonDebug_print(leonDebug_INFOR|leonDebug_FATAL, message, __VA_ARGS__)
#define leonDebug_FATAL_E(message, ...) leonDebug_print(leonDebug_INFOR|leonDebug_FATAL, message, __VA_ARGS__)

bool leonDebug_throwError(leonDebug_Exception error);