#include "memory.h"
#include "string.h"

#define MEMORY_SIZE 0x1000000 // 16MB
#define BLOCK_SIZE 4096

typedef struct memory_block {
    uint32_t size;
    bool free;
    struct memory_block* next;
} memory_block_t;

static memory_block_t* free_list = NULL;
static uint8_t memory_pool[MEMORY_SIZE];

void init_memory_manager(void) {
    free_list = (memory_block_t*)memory_pool;
    free_list->size = MEMORY_SIZE - sizeof(memory_block_t);
    free_list->free = true;
    free_list->next = NULL;
}

void* kmalloc(uint32_t size) {
    memory_block_t* current = free_list;
    memory_block_t* previous = NULL;
    
    size = (size + sizeof(memory_block_t) + BLOCK_SIZE - 1) & ~(BLOCK_SIZE - 1);
    
    while(current) {
        if(current->free && current->size >= size) {
            if(current->size > size + sizeof(memory_block_t) + BLOCK_SIZE) {
                memory_block_t* new_block = (memory_block_t*)((uint8_t*)current + sizeof(memory_block_t) + size);
                new_block->size = current->size - size - sizeof(memory_block_t);
                new_block->free = true;
                new_block->next = current->next;
                
                current->size = size;
                current->next = new_block;
            }
            
            current->free = false;
            return (void*)((uint8_t*)current + sizeof(memory_block_t));
        }
        
        previous = current;
        current = current->next;
    }
    
    return NULL;
}

void kfree(void* ptr) {
    if(!ptr) return;
    
    memory_block_t* block = (memory_block_t*)((uint8_t*)ptr - sizeof(memory_block_t));
    block->free = true;
    
    memory_block_t* current = free_list;
    while(current && current->next) {
        if(current->free && current->next->free) {
            current->size += current->next->size + sizeof(memory_block_t);
            current->next = current->next->next;
        }
        current = current->next;
    }
}

void memset(void* ptr, uint8_t value, uint32_t size) {
    uint8_t* p = (uint8_t*)ptr;
    while(size--) {
        *p++ = value;
    }
}

void memcpy(void* dest, const void* src, uint32_t size) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    while(size--) {
        *d++ = *s++;
    }
}