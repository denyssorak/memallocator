#include "../include/allocator.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef struct {
	Allocator *a;
	int thread_id;
} ThreadArgs;

void *worker(void *arg) {
	ThreadArgs *targs = (ThreadArgs *)arg;
	Allocator *a = targs->a;

	for (size_t i = 0; i < 100000; i++) {
		void *mem = allocate(a, 32);
		if (mem == NULL) {
			fprintf(stderr, "Thread %d: allocation failed on iteration %zu\n", targs->thread_id, i);
			continue;
		}
		char *bytes = (char *)mem;
		for (size_t j = 0; j < 32; j++) {
			bytes[j] = (char)(targs->thread_id + 1);
		}
		deallocate(a, &mem);
	}
	return NULL;
}

int main(void) {
	Allocator a;
	if (initAllocator(&a, 4096) != 0) {
		fprintf(stderr, "initAllocator failed\n");
		return 1;
	}

	size_t before_totalsize = a.totalsize;
	void *before_head = a.head;
	printf("Before: totalsize = %zu, head = %p\n", before_totalsize, before_head);

	pthread_t threads[8];
	ThreadArgs targs[8];

	for (size_t i = 0; i < 8; i++) {
		targs[i].a = &a;
		targs[i].thread_id = i;
		pthread_create(&threads[i], NULL, worker, &targs[i]);
	}

	for (size_t i = 0; i < 8; i++) {
		pthread_join(threads[i], NULL);
	}

	printf("After: totalsize = %zu, head = %p\n", a.totalsize, a.head);

	if (a.totalsize == before_totalsize && a.head == before_head) {
		printf("PASS: allocator returned to its original state.\n");
	} else {
		printf("MISMATCH: allocator state differs from the starting state.\n");
	}

	return 0;
}
