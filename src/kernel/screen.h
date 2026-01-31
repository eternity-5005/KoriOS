#ifndef SCREEN_H
#define SCREEN_H

#include "types.h"

enum vga_color {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHT_GREY = 7,
    DARK_GREY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    YELLOW = 14,
    WHITE = 15,
};

void clear_screen(void);
void print_char(char c);
void print_string(const char* str);
void print_hex(uint32_t n);
void print_dec(uint32_t n);
void set_color(uint8_t foreground, uint8_t background);
void move_cursor(uint8_t x, uint8_t y);
void get_cursor(uint8_t* x, uint8_t* y);
void scroll_screen(void);
void put_pixel(uint32_t x, uint32_t y, uint8_t color);
void draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint8_t color);
void draw_line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint8_t color);
void draw_circle(uint32_t x, uint32_t y, uint32_t r, uint8_t color);

#endif