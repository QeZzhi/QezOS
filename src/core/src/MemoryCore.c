#include "../inc/MemoryCore.h"
#include "../inc/asm_memory.h"

void* mem_copy(void* dest, const void* src, size_t n) { 
    return memcpy_fast(dest, src, n); 
}

void* mem_set(void* dest, int value, size_t n) { 
    return memset_fast(dest, value, n); 
}

int mem_compare(const void* a, const void* b, size_t n) { 
    return memcmp_fast(a, b, n); 
}

void* mem_move(void* dest, const void* src, size_t n) { 
    return memmove_fast(dest, src, n); 
}