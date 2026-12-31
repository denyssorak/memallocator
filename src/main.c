#include "../include/allocator.h"
#include <stdio.h>
#include <unistd.h>

#define MEM (5 * 1024 * 1024)

int main(void) {
	Allocator a;
	if (initAllocator(&a, 4096) != 0) {
		fprintf(stderr, "initAllocator failed\n");
		return 1;
	}

	printf("head address : %p\n", a.head);
	int *test = (int *)allocate(&a, MEM);
	printf("\ntest address : %p\nnew head address : %p\n", test, a.head);

	for (size_t i = 0; i < 128 / sizeof(int); i++) {
		test[i] = 7;
	}
	printf("\nWrote to memory successfully\n");

	test = reallocate(&a, (void *)&test, MEM * 2);
	printf("\ntest address after reallocate : %p\nnew head address : %p\n", test, a.head);

	for (size_t i = 0; i < 128 / sizeof(int) + 16; i++) {
		printf("%i", test[i]);
	}
	printf("\nRead from memory successfully\n");

	deallocate(&a, (void *)&test);
	printf("\ntest address : %p\n", test);

	return 0;
}
