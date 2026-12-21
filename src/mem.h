#pragma once

#include <stddef.h>
#define GROW_CAPACITY(cap) ((cap) < 8 ? 8 : (cap) * 2)
#define GROW_ARRAY(type, ptr, oldsize, newsize)                                \
	((type *)reallocate(ptr, sizeof(type) * oldsize,                       \
			    sizeof(type) * newsize))
#define FREE_ARRAY(type, ptr, size) reallocate(ptr, sizeof(type) * size, 0);

void *reallocate(void *ptr, size_t old_size, size_t new_size);
