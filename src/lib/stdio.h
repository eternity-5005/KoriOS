#ifndef STDIO_H
#define STDIO_H

#include "types.h"

#define EOF (-1)
#define BUFSIZ 1024
#define FOPEN_MAX 16

typedef struct FILE {
    int fd;
    uint32_t flags;
    uint32_t pos;
    char* buffer;
    uint32_t bufsize;
    uint32_t buflen;
    uint8_t ungetc;
} FILE;

extern FILE* stdin;
extern FILE* stdout;
extern FILE* stderr;

int printf(const char* format, ...);
int sprintf(char* str, const char* format, ...);
int snprintf(char* str, size_t size, const char* format, ...);
int vprintf(const char* format, va_list arg);
int vsprintf(char* str, const char* format, va_list arg);
int vsnprintf(char* str, size_t size, const char* format, va_list arg);

int putchar(int c);
int puts(const char* str);
int getchar(void);
char* gets(char* str);

FILE* fopen(const char* filename, const char* mode);
int fclose(FILE* stream);
size_t fread(void* ptr, size_t size, size_t count, FILE* stream);
size_t fwrite(const void* ptr, size_t size, size_t count, FILE* stream);
int fseek(FILE* stream, long offset, int whence);
long ftell(FILE* stream);
void rewind(FILE* stream);
int feof(FILE* stream);
int ferror(FILE* stream);
void clearerr(FILE* stream);
int fgetc(FILE* stream);
char* fgets(char* str, int num, FILE* stream);
int fputc(int c, FILE* stream);
int fputs(const char* str, FILE* stream);
int fprintf(FILE* stream, const char* format, ...);
int vfprintf(FILE* stream, const char* format, va_list arg);
int fscanf(FILE* stream, const char* format, ...);
int vfscanf(FILE* stream, const char* format, va_list arg);
int fflush(FILE* stream);
int remove(const char* filename);
int rename(const char* oldname, const char* newname);
FILE* tmpfile(void);
char* tmpnam(char* str);
void perror(const char* str);

#endif