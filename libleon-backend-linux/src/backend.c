#include <internal/backend.h>

/* STD */
#include <stdlib.h>

typedef struct {
	const char* type;
} XlibWindow;

LeonWindow xlibWindow() {
	XlibWindow* instance = malloc(sizeof(XlibWindow));

	return (LeonWindow) instance;
}