#ifndef VGA_H
#define VGA_H

#include "types.h"

#define VGA_AC_INDEX 0x3C0
#define VGA_AC_WRITE 0x3C0
#define VGA_AC_READ 0x3C1
#define VGA_MISC_WRITE 0x3C2
#define VGA_SEQ_INDEX 0x3C4
#define VGA_SEQ_DATA 0x3C5
#define VGA_DAC_READ_INDEX 0x3C7
#define VGA_DAC_WRITE_INDEX 0x3C8
#define VGA_DAC_DATA 0x3C9
#define VGA_MISC_READ 0x3CC
#define VGA_GC_INDEX 0x3CE
#define VGA_GC_DATA 0x3CF
#define VGA_CRTC_INDEX 0x3D4
#define VGA_CRTC_DATA 0x3D5
#define VGA_INSTAT_READ 0x3DA

#define VGA_NUM_SEQ_REGS 5
#define VGA_NUM_CRTC_REGS 25
#define VGA_NUM_GC_REGS 9
#define VGA_NUM_AC_REGS 21

void vga_init(void);
void vga_set_mode(uint32_t width, uint32_t height, uint32_t bpp);
void vga_set_palette(uint8_t index, uint8_t r, uint8_t g, uint8_t b);
void vga_get_palette(uint8_t index, uint8_t* r, uint8_t* g, uint8_t* b);
void vga_put_pixel(uint32_t x, uint32_t y, uint8_t color);
uint8_t vga_get_pixel(uint32_t x, uint32_t y);
void vga_draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint8_t color);
void vga_draw_line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint8_t color);
void vga_draw_circle(uint32_t x, uint32_t y, uint32_t r, uint8_t color);
void vga_fill(uint8_t color);
void vga_copy_rect(uint32_t src_x, uint32_t src_y, uint32_t dst_x, uint32_t dst_y, uint32_t w, uint32_t h);
void vga_scroll(uint32_t lines);
void vga_set_cursor(uint32_t x, uint32_t y);
void vga_get_cursor(uint32_t* x, uint32_t* y);
void vga_hide_cursor(void);
void vga_show_cursor(void);
void vga_set_font(uint8_t* font_data);
void vga_draw_char(uint32_t x, uint32_t y, char c, uint8_t fg, uint8_t bg);
void vga_draw_string(uint32_t x, uint32_t y, const char* str, uint8_t fg, uint8_t bg);

#endif