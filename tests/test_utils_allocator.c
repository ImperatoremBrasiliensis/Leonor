#include <stdio.h>

#include <Leonor/Utils/Allocator.h>

typedef struct {
	int num;
	const char* ring;
} s;

typedef struct {
	const char* ring;
	int num;
} s2;

typedef struct {
	const char* ring;
	int num;
} s3;

int main() {
	LeonAllocator allocator = leonAllocator(144);

	s* mem = leonAllocator_alloc(allocator, 32);
	printf("m %p\n", mem);
	*mem = (s) {
		2,
		"Olá mundo!"
	};
	printf("1: %s; %zu.\n", mem->ring, (size_t) &mem->ring);
	leonAllocator_mapBlock(allocator);
	leonAllocator_free(allocator, mem);
	leonAllocator_mapBlock(allocator);

	s2* mem2 = leonAllocator_alloc(allocator, sizeof(s2));
	*mem2 = (s2) {
		"Olá mundel!",
		2
	};
	printf("2: %s; %zu.\n", mem2->ring, (size_t) &mem2->ring);
	leonAllocator_mapBlock(allocator);

	s3* mem3 = leonAllocator_alloc(allocator, sizeof(s3));
	*mem3 = (s3) {
		"Olá mundo3!",
		5
	};
	printf("3: %s; %zu.\n", mem3->ring, (size_t) &mem3->ring);

	leonAllocator_mapBlock(allocator);
	return 0;
}