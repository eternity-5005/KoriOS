#include "screen.h"
#include "io.h"

static uint16_t* video_memory = (uint16_t*)0xB8000;
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

void clear_screen(void) {
    uint8_t attribute = (BLACK << 4) | (WHITE & 0x0F);
    uint16_t blank = 0x20 | (attribute << 8);
    
    for(int i = 0; i < 80 * 25; i++) {
        video_memory[i] = blank;
    }
    
    cursor_x = 0;
    cursor_y = 0;
    move_cursor();
}

void print_char(char c) {
    uint8_t attribute = (BLACK << 4) | (WHITE & 0x0F);
    uint16_t* location;
    
    if(c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if(c == '\t') {
        cursor_x = (cursor_x + 4) & ~(4 - 1);
    } else if(c == '\r') {
        cursor_x = 0;
    } else if(c == '\b') {
        if(cursor_x > 0) {
            cursor_x--;
        }
    } else {
        location = video_memory + (cursor_y * 80 + cursor_x);
        *location = c | (attribute << 8);
        cursor_x++;
    }
    
    if(cursor_x >= 80) {
        cursor_x = 0;
        cursor_y++;
    }
    
    if(cursor_y >= 25) {
        scroll_screen();
        cursor_y = 24;
    }
    
    move_cursor();
}

void print_string(const char* str) {
    while(*str) {
        print_char(*str++);
    }
}

void move_cursor(void) {
    uint16_t cursor_location = cursor_y * 80 + cursor_x;
    outb(0x3D4, 14);
    outb(0x3D5, cursor_location >> 8);
    outb(0x3D4, 15);
    outb(0x3D5, cursor_location);
}

void scroll_screen(void) {
    uint8_t attribute = (BLACK << 4) | (WHITE & 0x0F);
    uint16_t blank = 0x20 | (attribute << 8);
    
    for(int i = 0; i < 24 * 80; i++) {
        video_memory[i] = video_memory[i + 80];
    }
    
    for(int i = 24 * 80; i < 25 * 80; i++) {
        video_memory[i] = blank;
    }
}