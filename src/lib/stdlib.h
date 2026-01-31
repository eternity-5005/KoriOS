#ifndef STDLIB_H
#define STDLIB_H

#include "types.h"

#define RAND_MAX 32767

void* malloc(size_t size);
void free(void* ptr);
void* realloc(void* ptr, size_t size);
void* calloc(size_t num, size_t size);
int rand(void);
void srand(unsigned int seed);
int abs(int n);
long labs(long n);
int atexit(void (*func)(void));
void exit(int status);
void abort(void);
char* getenv(const char* name);
int setenv(const char* name, const char* value, int overwrite);
int unsetenv(const char* name);
int system(const char* command);
void qsort(void* base, size_t num, size_t size, int (*compar)(const void*, const void*));
void* bsearch(const void* key, const void* base, size_t num, size_t size, int (*compar)(const void*, const void*));
int mblen(const char* s, size_t n);
size_t mbstowcs(wchar_t* dest, const char* src, size_t max);
size_t wcstombs(char* dest, const wchar_t* src, size_t max);
long strtol(const char* str, char** endptr, int base);
unsigned long strtoul(const char* str, char** endptr, int base);
double strtod(const char* str, char** endptr);
float strtof(const char* str, char** endptr);

#endif