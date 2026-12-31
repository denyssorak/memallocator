# Memory Allocator

Custom memory allocator written from scratch in C.

## Roadmap

 - [x] Create a Memory Free List initialization
 - [x] Allocate Function
 - [x] Deallocate Function (Make sure the allocator reuses memory if possible and doesn't if not possbile)
 - [x] Create memory merging (merge the memory previously used so it can be reused with greater size)
 - [x] Reallocate Function (Let the user reallocate memory instead of doing the whole deallocate/allocate cycle)
 - [x] Callocate for allocating memory for multiple elements of size n bytes each
 - [x] Ensure Thread safety
 - [x] Implement mmap for large allocations
 - [x] Package as a static/shared library

# Memory Allocator — Usage

## Building

Build the static library with:

    make static

This produces `libmemalloc.a` in the project root (just allocator.o and freeblock.o archived together — not the test harness's main.o).

To use it in another program:

    gcc -Wall -Wextra -O2 -Iinclude yourprogram.c -L<path-to-memallocator> -lmemalloc -o yourprogram

`-Iinclude` locates `allocator.h`; `-L<path>` tells the linker where to find `libmemalloc.a`; `-lmemalloc` links against it.

## Setting up an allocator

```c
#include "allocator.h"

Allocator a;
if (initAllocator(&a, 4096) != 0) {
    // pool couldn't be reserved
}
```

`initAllocator` reserves a fixed-size pool of `poolsize` bytes via `sbrk` for small/medium allocations. This pool does not grow after initialization, so pick a size based on what you expect to allocate from it. Allocations at or above 4MB bypass this pool entirely (see below), so the pool size only needs to cover your smaller allocation needs.

## Allocating memory

    void *allocate(Allocator *a, size_t size);

Returns at least `size` usable bytes, or `NULL` on failure (check `errno`, set to `ENOMEM`). Requests under 4MB come from the fixed pool; requests at or above 4MB go straight to the OS via `mmap`, independent of the pool's remaining space.

    void *callocate(Allocator *a, size_t n, size_t size);

Like `allocate`, but for `n` elements of `size` bytes each, zero-initialized. Returns `NULL` if `n == 0`, `size == 0`, or if `n * size` would overflow.

## Freeing memory

    void deallocate(Allocator *a, void **mem);

Frees the block pointed to by `*mem`. Note the double pointer — pass the *address* of your pointer variable, not the pointer's value:

```c
int *data = allocate(&a, 128);
...
deallocate(&a, (void *)&data);
```

This is required because `deallocate` sets `*mem = NULL` after freeing, so your variable isn't left dangling. Passing the pointer's value instead of its address is the single most common mistake with this API — it will not do what you expect. Calling with `*mem == NULL` is a safe no-op.

## Resizing memory

    void *reallocate(Allocator *a, void **mem, size_t newsize);

Resizes the block at `*mem` to `newsize` bytes, preserves as much of the original data as fits, and returns the new pointer. Takes the address of your pointer variable, same as `deallocate`.

- If `*mem == NULL`, behaves like `allocate(a, newsize)`.
- If `newsize == 0`, frees the block and returns `NULL`.
- On failure, returns `NULL` and leaves the original block completely untouched — always check the return value before overwriting your pointer variable, same as the standard library's `realloc`.
- If either the old block or the new size crosses the 4MB threshold, the block always moves to a fresh location; pool-to-pool resizes below the threshold may happen in place.

## Thread safety

All of the above are safe to call concurrently from multiple threads on the same `Allocator` instance — shared pool state is protected internally. No external locking needed.

## Minimal example

```c
#include "allocator.h"
#include <stdio.h>

int main(void) {
    Allocator a;
    if (initAllocator(&a, 4096) != 0) {
        fprintf(stderr, "initAllocator failed\n");
        return 1;
    }

    int *nums = (int *)allocate(&a, 10 * sizeof(int));
    if (nums == NULL) {
        fprintf(stderr, "allocate failed\n");
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        nums[i] = i * i;
    }

    for (int i = 0; i < 10; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    deallocate(&a, (void *)&nums);

    return 0;
}
```
