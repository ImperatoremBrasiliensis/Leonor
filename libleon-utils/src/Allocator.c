#include <Leonor/Utils/Allocator.h>

/* STD */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define size_mask (~(size_t)7u)
#define in_use_bit ((size_t)1u)

#define create_new_chunk(place, cSize, inUse) ((place)->size = ((place)->size & size_mask| inUse & ~size_mask))

#define set_chunk_in_use(c, inUse) (c->size = (c->size & ~in_use_bit | (inUse? in_use_bit : ~in_use_bit)))
#define set_chunk_size(c, cSize) (c->size = (c->size & ~size_mask | cSize & size_mask))

#define get_chunk_size(c) ((c)->size & ~size_mask)

#define next_chunk_of(c) ((chunk*)((char*)c + sizeof(chunk) + get_chunk_size(c)))
#define prev_chunk_of(c) ((chunk*)((char*)c - (sizeof(chunk) + get_chunk_size(c))))

#define goto_next_chunk(c) (c = next_chunk_of(c))
#define goto_prev_chunk(c) (c = next_chunk_of(c))

#define is_chunk_out(c, cSize) (((size_t)c + sizeof(chunk) + cSize) > ((size_t)allocator->block + (size_t)allocator->blockSize))
#define is_chunk_in_use(c) ((c)->size & in_use_bit)

#define chunk_size offsetof(chunk, data)

#define align_chunk_data_ptr(c, alignment) (((uintptr_t)(c)->data + alignment) & ~alignment)

typedef struct {
	size_t size:32;
	size_t psize:32;
	alignas(8) char data[];
} chunk;

typedef struct LeonAllocator_s {
	size_t blockSize;
	chunk* firstChunk;
	alignas(8) char block[];
} allocator_t;

void* leonAllocator_alloc(LeonAllocator allocator, uint32_t size, uint64_t alignment) {
	// %size with alignment 8.
	uint32_t aligned_size = (size + alignment) & ~alignment;

	// Looks for free chunks.
	for (
	    chunk* c = (chunk*) allocator->block;
	    !is_chunk_out(c, offsetof(chunk, data));
	    goto_next_chunk(c)
	) {
		if (is_chunk_in_use(c))
			continue;

		// If the current chunk is the RC.
		if (!c->size) {
			/*
			 * Checks if the chunk (with alignment, if it has any)
			 * will stay out of allocator memory block bounds.
			 */
			if (is_chunk_out(align_chunk_data_ptr(c, alignment), size))
				return nullptr;

			c = (chunk*) ((uintptr_t) align_chunk_data_ptr(c, alignment) - chunk_size);

			// Creates the new chunk in the current place.
			create_new_chunk(c, size, true);

			// Moves the RC to after the this chunk.
			*next_chunk_of(c) = (chunk) {
				.psize = size
			};

			if (!c->psize)
				allocator->firstChunk = c;
			else {
				chunk* prevChunk = prev_chunk_of(c);
				uintptr_t padding = align_chunk_data_ptr(c, alignment) - (uintptr_t) c->data;
				set_chunk_size(prevChunk, get_chunk_size(prevChunk) + padding);
			}

			// Resturns a pointer to the allocation.
			return c->data;
		}

		/*
		 * If c points not to the RC & and it points to
		 * another chunk that is equal or bigger than %size in
		 * size, returns an existing chunk &, if necessary, 
		 * splits it.
		 */
		if (c->size >= size) {
			uintptr_t padding = align_chunk_data_ptr(c, alignment) - chunk_size;

			if (padding >= chunk_size + 1) {
				chunk* newChunk = c - padding;
				printf("newChunk: %p; chunkptr: %p.\n", newChunk, c);

				create_new_chunk(newChunk, padding - chunk_size, false);
				next_chunk_of(newChunk)->psize = get_chunk_size(newChunk);
			} else {
				prev_chunk_of(c)->size = get_chunk_size(prev_chunk_of(c)) + padding;
			}

			if (get_chunk_size(c) - padding > size + chunk_size + 1) {
				create_new_chunk(c + size, size - chunk_size, false);
				()
			}

			c = (chunk*) ((uintptr_t) align_chunk_data_ptr(c, alignment) - chunk_size);
			create_new_chunk(c, size, true);

			return c->data;
		}
	}

	return nullptr;
}

bool leonAllocator_free(LeonAllocator allocator, void* ptr) {
	if (!allocator || !ptr)
		return false;

	if ((size_t) allocator->block >= (size_t) ptr && (size_t) ptr >= (size_t) allocator->block + allocator->blockSize)
		return false;

	chunk* c = (chunk*) ptr - 1;

	set_chunk_in_use(c, false);

	return true;
}

bool leonAllocator_mapBlock(LeonAllocator allocator) {
	chunk* c = (chunk*) allocator->block;

	for (int i = 1; true; i++) {
		if (!c->psize && !c->size && i == 1) {
			fputs("All the reserved block is free.\n", stderr);
			return true;
		}

		if (c->size) {
			printf("\e[1mChunk\e[0m %d:\n", i);
			printf("  |-size: %zu.\n", get_chunk_size(c));
			printf("  |-used: %s.\n", is_chunk_in_use(c) ? "true" : "false");
		}

		if (!c->size) {
			printf("\e[1mRemaining Chunk\e[0m:\n");
			printf("  |-remaining memory: %td.\n", (allocator->block + allocator->blockSize) - c->data);
			printf("\nBlock: %zu;\n Ptr: %zu.\n", (size_t) allocator->block, (size_t) c);
			return true;
		}

		goto_next_chunk(c);
	}
}

LeonAllocator leonAllocator(size_t capacity) {
	allocator_t* allocation = calloc(1, sizeof(allocator_t) + capacity);
	if (!allocation)
		return nullptr;

	allocation->blockSize = capacity;

	chunk* remainingChunk = (chunk*) &allocation->block;
	*remainingChunk = (chunk) {};

	return allocation;
}

LeonAllocator leonAllocator__(LeonAllocator allocator) {
	// Free the allocated memory chunk.
	free(allocator->block);
	*allocator = (allocator_t) {};

	// Free the allocator and return nullptr.
	free(allocator);
	return nullptr;
}
