#pragma once

/* STD */
#include <stddef.h>

typedef struct LeonVector_s* LeonVector;

LeonVector leonVector(size_t typeSize);

LeonVector leonVector__(LeonVector* vector);