#ifndef MEMORY_CORE_H
#define MEMORY_CORE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void* mem_copy(void* dest, const void* src, size_t n);
void* mem_set(void* dest, int value, size_t n);
int mem_compare(const void* a, const void* b, size_t n);
void* mem_move(void* dest, const void* src, size_t n);

#ifdef __cplusplus
}
#endif

#endif