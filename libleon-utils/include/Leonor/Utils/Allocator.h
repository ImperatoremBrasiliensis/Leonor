#pragma once

/* STD */
#include <stddef.h>
#include <stdint.h>

typedef enum: uint32_t {
	LEON_ALLOCATOR_ALIGN_8B = 7u,
	LEON_ALLOCATOR_ALIGN_16B = 15u,
	LEON_ALLOCATOR_ALIGN_32B = 31u,
	LEON_ALLOCATOR_ALIGN_64B = 63u
} LeonAllocator_Alignment;

typedef struct LeonAllocator_s* LeonAllocator;

LeonAllocator leonAllocator(size_t capacity);

LeonAllocator leonAllocator__(LeonAllocator allocator);

void* leonAllocator_alloc(LeonAllocator allocator, uint32_t size, uint32_t alignment);

bool leonAllocator_free(LeonAllocator allocator, void* ptr);

bool leonAllocator_mapBlock(LeonAllocator allocator);