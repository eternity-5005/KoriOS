#include "stdio.h"
#include "string.h"
#include "screen.h"
#include "io.h"

static FILE std_streams[3] = {
    {0, 0, 0, NULL, 0, 0, 0},
    {1, 0, 0, NULL, 0, 0, 0},
    {2, 0, 0, NULL, 0, 0, 0}
};

FILE* stdin = &std_streams[0];
FILE* stdout = &std_streams[1];
FILE* stderr = &std_streams[2];

static char printf_buffer[1024];

static int format_specifier(char spec, va_list* args, char* buffer, int* pos) {
    switch (spec) {
        case 'c': {
            char c = (char)va_arg(*args, int);
            if (*pos < 1023) buffer[(*pos)++] = c;
            break;
        }
        case 's': {
            char* s = va_arg(*args, char*);
            while (*s && *pos < 1023) {
                buffer[(*pos)++] = *s++;
            }
            break;
        }
        case 'd': {
            int n = va_arg(*args, int);
            char num[32];
            itoa(n, num, 10);
            char* p = num;
            while (*p && *pos < 1023) {
                buffer[(*pos)++] = *p++;
            }
            break;
        }
        case 'u': {
            unsigned int n = va_arg(*args, unsigned int);
            char num[32];
            utoa(n, num, 10);
            char* p = num;
            while (*p && *pos < 1023) {
                buffer[(*pos)++] = *p++;
            }
            break;
        }
        case 'x': {
            unsigned int n = va_arg(*args, unsigned int);
            char num[32];
            utoa(n, num, 16);
            char* p = num;
            while (*p && *pos < 1023) {
                buffer[(*pos)++] = *p++;
            }
            break;
        }
        case 'p': {
            void* p = va_arg(*args, void*);
            buffer[(*pos)++] = '0';
            buffer[(*pos)++] = 'x';
            
            char num[32];
            utoa((uint32_t)p, num, 16);
            
            int len = strlen(num);
            int zeros = 8 - len;
            for (int i = 0; i < zeros && *pos < 1023; i++) {
                buffer[(*pos)++] = '0';
            }
            
            char* q = num;
            while (*q && *pos < 1023) {
                buffer[(*pos)++] = *q++;
            }
            break;
        }
        case '%': {
            if (*pos < 1023) buffer[(*pos)++] = '%';
            break;
        }
    }
    return 0;
}

int printf(const char* format, ...) {
    va_list args;
    va_start(args, format);
    int result = vprintf(format, args);
    va_end(args);
    return result;
}

int sprintf(char* str, const char* format, ...) {
    va_list args;
    va_start(args, format);
    int result = vsprintf(str, format, args);
    va_end(args);
    return result;
}

int snprintf(char* str, size_t size, const char* format, ...) {
    va_list args;
    va_start(args, format);
    int result = vsnprintf(str, size, format, args);
    va_end(args);
    return result;
}

int vprintf(const char* format, va_list arg) {
    int pos = 0;
    printf_buffer[0] = 0;
    
    while (*format && pos < 1023) {
        if (*format == '%') {
            format++;
            if (*format) {
                format_specifier(*format, &arg, printf_buffer, &pos);
            }
        } else {
            printf_buffer[pos++] = *format;
        }
        format++;
    }
    
    printf_buffer[pos] = 0;
    print_string(printf_buffer);
    
    return pos;
}

int vsprintf(char* str, const char* format, va_list arg) {
    int pos = 0;
    
    while (*format && pos < 1023) {
        if (*format == '%') {
            format++;
            if (*format) {
                format_specifier(*format, &arg, str, &pos);
            }
        } else {
            str[pos++] = *format;
        }
        format++;
    }
    
    str[pos] = 0;
    return pos;
}

int vsnprintf(char* str, size_t size, const char* format, va_list arg) {
    if (size == 0) return 0;
    
    int pos = 0;
    
    while (*format && pos < (int)size - 1) {
        if (*format == '%') {
            format++;
            if (*format) {
                format_specifier(*format, &arg, str, &pos);
            }
        } else {
            str[pos++] = *format;
        }
        format++;
    }
    
    str[pos] = 0;
    return pos;
}

int putchar(int c) {
    print_char((char)c);
    return c;
}

int puts(const char* str) {
    print_string(str);
    print_char('\n');
    return 0;
}

int getchar(void) {
    return keyboard_getchar();
}

char* gets(char* str) {
    char* ptr = str;
    char c;
    
    while ((c = keyboard_getchar()) != '\n' && c != '\r') {
        if (c == '\b') {
            if (ptr > str) {
                ptr--;
                print_char('\b');
            }
        } else {
            *ptr++ = c;
            print_char(c);
        }
    }
    
    *ptr = 0;
    print_char('\n');
    
    return str;
}

FILE* fopen(const char* filename, const char* mode) {
    print_string("fopen not implemented\n");
    return NULL;
}

int fclose(FILE* stream) {
    print_string("fclose not implemented\n");
    return EOF;
}

size_t fread(void* ptr, size_t size, size_t count, FILE* stream) {
    print_string("fread not implemented\n");
    return 0;
}

size_t fwrite(const void* ptr, size_t size, size_t count, FILE* stream) {
    print_string("fwrite not implemented\n");
    return 0;
}

int fseek(FILE* stream, long offset, int whence) {
    print_string("fseek not implemented\n");
    return EOF;
}

long ftell(FILE* stream) {
    print_string("ftell not implemented\n");
    return -1L;
}

void rewind(FILE* stream) {
    print_string("rewind not implemented\n");
}

int feof(FILE* stream) {
    print_string("feof not implemented\n");
    return 0;
}

int ferror(FILE* stream) {
    print_string("ferror not implemented\n");
    return 0;
}

void clearerr(FILE* stream) {
    print_string("clearerr not implemented\n");
}

int fgetc(FILE* stream) {
    print_string("fgetc not implemented\n");
    return EOF;
}

char* fgets(char* str, int num, FILE* stream) {
    print_string("fgets not implemented\n");
    return NULL;
}

int fputc(int c, FILE* stream) {
    print_string("fputc not implemented\n");
    return EOF;
}

int fputs(const char* str, FILE* stream) {
    print_string("fputs not implemented\n");
    return EOF;
}

int fprintf(FILE* stream, const char* format, ...) {
    print_string("fprintf not implemented\n");
    return EOF;
}

int vfprintf(FILE* stream, const char* format, va_list arg) {
    print_string("vfprintf not implemented\n");
    return EOF;
}

int fscanf(FILE* stream, const char* format, ...) {
    print_string("fscanf not implemented\n");
    return EOF;
}

int vfscanf(FILE* stream, const char* format, va_list arg) {
    print_string("vfscanf not implemented\n");
    return EOF;
}

int fflush(FILE* stream) {
    print_string("fflush not implemented\n");
    return EOF;
}

int remove(const char* filename) {
    print_string("remove not implemented\n");
    return -1;
}

int rename(const char* oldname, const char* newname) {
    print_string("rename not implemented\n");
    return -1;
}

FILE* tmpfile(void) {
    print_string("tmpfile not implemented\n");
    return NULL;
}

char* tmpnam(char* str) {
    print_string("tmpnam not implemented\n");
    return NULL;
}

void perror(const char* str) {
    if (str) {
        print_string(str);
        print_string(": ");
    }
    print_string("Error occurred\n");
}