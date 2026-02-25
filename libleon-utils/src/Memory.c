#include <Leonor/Utils/Memory.h>

/* STD */
#include <stdlib.h>

typedef struct LeonVector_s {
	void* content;
	size_t typeSize;
	size_t capacity;
} vector_t;

LeonVector leonVector(size_t typeSize) {
	vector_t* v = malloc(sizeof(vector_t));

	*v = (vector_t) {
		.capacity = 4,
		.typeSize = typeSize
	};

	v->content = malloc(v->typeSize * v->capacity);

	return v;
}

LeonVector leonVector__(LeonVector* vector) {
	free(vector);

	return nullptr;
}