#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"

void init_memory_manager(void);
void* kmalloc(size_t size);
void kfree(void* ptr);
void* krealloc(void* ptr, size_t size);
void* kcalloc(size_t num, size_t size);
size_t get_total_memory(void);
size_t get_free_memory(void);
size_t get_used_memory(void);
void memory_dump(void);
void* align_ptr(void* ptr, size_t alignment);
uint32_t get_physical_address(void* virtual_addr);
void* get_virtual_address(uint32_t physical_addr);
void map_page(void* virtual_addr, uint32_t physical_addr, uint32_t flags);
void unmap_page(void* virtual_addr);
void* alloc_pages(size_t count);
void free_pages(void* ptr, size_t count);
void* alloc_aligned(size_t size, size_t alignment);
void memory_protect(void* addr, size_t size, uint32_t flags);
void memory_unprotect(void* addr, size_t size);

#endif