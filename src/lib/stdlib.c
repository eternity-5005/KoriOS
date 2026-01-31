#include "stdlib.h"
#include "memory.h"
#include "string.h"

static unsigned long next = 1;

void* malloc(size_t size) {
    return kmalloc(size);
}

void free(void* ptr) {
    kfree(ptr);
}

void* realloc(void* ptr, size_t size) {
    return krealloc(ptr, size);
}

void* calloc(size_t num, size_t size) {
    return kcalloc(num, size);
}

int rand(void) {
    next = next * 1103515245 + 12345;
    return (unsigned int)(next / 65536) % 32768;
}

void srand(unsigned int seed) {
    next = seed;
}

int abs(int n) {
    return n < 0 ? -n : n;
}

long labs(long n) {
    return n < 0 ? -n : n;
}

static void (*exit_funcs[32])(void) = {0};
static int exit_func_count = 0;

int atexit(void (*func)(void)) {
    if (exit_func_count >= 32) return -1;
    exit_funcs[exit_func_count++] = func;
    return 0;
}

void exit(int status) {
    for (int i = exit_func_count - 1; i >= 0; i--) {
        if (exit_funcs[i]) {
            exit_funcs[i]();
        }
    }
    
    print_string("Process exited with status: ");
    print_dec(status);
    print_string("\n");
    
    while (1);
}

void abort(void) {
    print_string("Program aborted\n");
    exit(1);
}

char* getenv(const char* name) {
    print_string("getenv not implemented\n");
    return NULL;
}

int setenv(const char* name, const char* value, int overwrite) {
    print_string("setenv not implemented\n");
    return -1;
}

int unsetenv(const char* name) {
    print_string("unsetenv not implemented\n");
    return -1;
}

int system(const char* command) {
    print_string("system not implemented\n");
    return -1;
}

void qsort(void* base, size_t num, size_t size, int (*compar)(const void*, const void*)) {
    if (num <= 1) return;
    
    char* bytes = (char*)base;
    char* pivot = bytes + (num - 1) * size;
    char* i = bytes - size;
    
    for (char* j = bytes; j < pivot; j += size) {
        if (compar(j, pivot) < 0) {
            i += size;
            for (size_t k = 0; k < size; k++) {
                char tmp = i[k];
                i[k] = j[k];
                j[k] = tmp;
            }
        }
    }
    
    i += size;
    for (size_t k = 0; k < size; k++) {
        char tmp = i[k];
        i[k] = pivot[k];
        pivot[k] = tmp;
    }
    
    size_t left = (i - bytes) / size;
    size_t right = num - left - 1;
    
    qsort(bytes, left, size, compar);
    qsort(i + size, right, size, compar);
}

void* bsearch(const void* key, const void* base, size_t num, size_t size, int (*compar)(const void*, const void*)) {
    size_t low = 0;
    size_t high = num;
    
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        char* mid_ptr = (char*)base + mid * size;
        int cmp = compar(key, mid_ptr);
        
        if (cmp == 0) {
            return mid_ptr;
        } else if (cmp < 0) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    
    return NULL;
}

int mblen(const char* s, size_t n) {
    if (s == NULL || n == 0) return 0;
    return 1;
}

size_t mbstowcs(wchar_t* dest, const char* src, size_t max) {
    size_t i;
    for (i = 0; i < max && src[i]; i++) {
        if (dest) dest[i] = src[i];
    }
    if (dest && i < max) dest[i] = 0;
    return i;
}

size_t wcstombs(char* dest, const wchar_t* src, size_t max) {
    size_t i;
    for (i = 0; i < max && src[i]; i++) {
        if (dest) dest[i] = src[i];
    }
    if (dest && i < max) dest[i] = 0;
    return i;
}

long strtol(const char* str, char** endptr, int base) {
    print_string("strtol not implemented\n");
    return atol(str);
}

unsigned long strtoul(const char* str, char** endptr, int base) {
    print_string("strtoul not implemented\n");
    return atol(str);
}

double strtod(const char* str, char** endptr) {
    print_string("strtod not implemented\n");
    return 0.0;
}

float strtof(const char* str, char** endptr) {
    print_string("strtof not implemented\n");
    return 0.0f;
}