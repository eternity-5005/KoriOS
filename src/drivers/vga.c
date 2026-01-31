#include "vga.h"
#include "io.h"
#include "string.h"

void vga_init(void) {
    print_string("VGA driver initialized\n");
}

void vga_set_mode(uint32_t width, uint32_t height, uint32_t bpp) {
    print_string("VGA set mode not implemented\n");
}

void vga_set_palette(uint8_t index, uint8_t r, uint8_t g, uint8_t b) {
    outb(VGA_DAC_WRITE_INDEX, index);
    outb(VGA_DAC_DATA, r >> 2);
    outb(VGA_DAC_DATA, g >> 2);
    outb(VGA_DAC_DATA, b >> 2);
}

void vga_get_palette(uint8_t index, uint8_t* r, uint8_t* g, uint8_t* b) {
    outb(VGA_DAC_READ_INDEX, index);
    *r = inb(VGA_DAC_DATA) << 2;
    *g = inb(VGA_DAC_DATA) << 2;
    *b = inb(VGA_DAC_DATA) << 2;
}

void vga_put_pixel(uint32_t x, uint32_t y, uint8_t color) {
    print_string("vga_put_pixel not implemented\n");
}

uint8_t vga_get_pixel(uint32_t x, uint32_t y) {
    print_string("vga_get_pixel not implemented\n");
    return 0;
}

void vga_draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint8_t color) {
    print_string("vga_draw_rect not implemented\n");
}

void vga_draw_line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint8_t color) {
    print_string("vga_draw_line not implemented\n");
}

void vga_draw_circle(uint32_t x, uint32_t y, uint32_t r, uint8_t color) {
    print_string("vga_draw_circle not implemented\n");
}

void vga_fill(uint8_t color) {
    print_string("vga_fill not implemented\n");
}

void vga_copy_rect(uint32_t src_x, uint32_t src_y, uint32_t dst_x, uint32_t dst_y, uint32_t w, uint32_t h) {
    print_string("vga_copy_rect not implemented\n");
}

void vga_scroll(uint32_t lines) {
    print_string("vga_scroll not implemented\n");
}

void vga_set_cursor(uint32_t x, uint32_t y) {
    move_cursor(x, y);
}

void vga_get_cursor(uint32_t* x, uint32_t* y) {
    get_cursor(x, y);
}

void vga_hide_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, 0x20);
}

void vga_show_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 14);
    outb(0x3D4, 0x0B);
    outb(0x3D5, 15);
}

void vga_set_font(uint8_t* font_data) {
    print_string("vga_set_font not implemented\n");
}

void vga_draw_char(uint32_t x, uint32_t y, char c, uint8_t fg, uint8_t bg) {
    print_string("vga_draw_char not implemented\n");
}

void vga_draw_string(uint32_t x, uint32_t y, const char* str, uint8_t fg, uint8_t bg) {
    print_string("vga_draw_string not implemented\n");
}