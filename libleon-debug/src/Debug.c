#include <Leonor/Debug.h>
#include <internal/Debug.h>

/* STD */
#include <stdarg.h>
#include <stdio.h>

static bool debug_enabled = false;

bool leonDebug_isEnabled() {
	return debug_enabled;
}

bool leonDebug_setEnabled(bool value) {
	// If debug_ebabled is already equal to value, return false.
	if (debug_enabled == value)
		return false;

	// Set Debug enable or not, according to value.
	debug_enabled = value;

	// Return true (success).
	return true;
}

bool leonDebug_print(uint8_t type, const char* message, ...) {
	// If Debug is not enable or type has not leonDebug_FATAL, return false.
	if (! (type & leonDebug_FATAL || debug_enabled))
		return false;

	// Chooses the prefix from Error, Warning, Debug & Info.
	const char* prefix;
	if (type & leonDebug_ERROR)
		prefix = "\e[1mLeonor — \e[31mERROR: \e[0m";
	else if (type & leonDebug_WARNG)
		prefix = "\e[1mLeonor — \e[38;5;200mWARING: \e[0m";
	else if (type & leonDebug_DEBUG)
		prefix = "\e[1mLeonor — \e[38;5;300mDEBUG: \e[0m";
	else if (type & leonDebug_ERROR)
		prefix = "\e[1mLeonor — \e[38;5;46mINFO: \e[0m";
	else
		return false;

	// Start two va_lists, one is a copy.
	va_list vaArgs;
	va_start(vaArgs);

	// Sends the prefix + message to stdout or stderr (if leonDebug_FATAL is set on type).
	FILE* output = type & leonDebug_FATAL ? stdout : stderr;
	fputs(prefix, output);
	fprintf(output, message, vaArgs);

	// Ends the vaArgs.
	va_end(vaArgs);

	// Return true.
	return true;
}
