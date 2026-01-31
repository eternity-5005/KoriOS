#include "keyboard.h"
#include "io.h"
#include "screen.h"
#include "string.h"

static char keyboard_buffer[KEYBOARD_BUFFER_SIZE];
static uint32_t buffer_start = 0;
static uint32_t buffer_end = 0;
static uint32_t buffer_count = 0;

static uint8_t modifiers = 0;
static uint8_t caps_lock = 0;
static uint8_t num_lock = 0;
static uint8_t scroll_lock = 0;

static const char keyboard_map[] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 0,
    0, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', 0, 0,
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '7', '8', '9', '-', '4',
    '5', '6', '+', '1', '2', '3', '0', '.', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static const char keyboard_map_shift[] = {
    0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', 0,
    0, 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', 0, 0,
    'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0, '|',
    'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '7', '8', '9', '-', '4',
    '5', '6', '+', '1', '2', '3', '0', '.', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

void keyboard_buffer_put(char c) {
    if (buffer_count < KEYBOARD_BUFFER_SIZE) {
        keyboard_buffer[buffer_end] = c;
        buffer_end = (buffer_end + 1) % KEYBOARD_BUFFER_SIZE;
        buffer_count++;
    }
}

char keyboard_buffer_get(void) {
    if (buffer_count == 0) return 0;
    
    char c = keyboard_buffer[buffer_start];
    buffer_start = (buffer_start + 1) % KEYBOARD_BUFFER_SIZE;
    buffer_count--;
    
    return c;
}

void init_keyboard(void) {
    memset(keyboard_buffer, 0, KEYBOARD_BUFFER_SIZE);
    buffer_start = 0;
    buffer_end = 0;
    buffer_count = 0;
    modifiers = 0;
    
    outb(0x64, 0xAE);
    outb(0x64, 0x20);
    uint8_t status = (inb(0x60) | 1) & ~0x10;
    outb(0x64, 0x60);
    outb(0x60, status);
    
    irq_install_handler(IRQ1, keyboard_handler);
}

uint8_t keyboard_read(void) {
    return inb(0x60);
}

uint8_t keyboard_getchar(void) {
    return keyboard_buffer_get();
}

uint8_t keyboard_available(void) {
    return buffer_count > 0;
}

void keyboard_clear(void) {
    buffer_start = 0;
    buffer_end = 0;
    buffer_count = 0;
}

void keyboard_set_leds(uint8_t scroll, uint8_t num, uint8_t caps) {
    scroll_lock = scroll;
    num_lock = num;
    caps_lock = caps;
    
    uint8_t leds = 0;
    if (scroll_lock) leds |= 1;
    if (num_lock) leds |= 2;
    if (caps_lock) leds |= 4;
    
    outb(0x64, 0xED);
    while ((inb(0x64) & 2));
    outb(0x60, leds);
}

void keyboard_set_repeat_rate(uint8_t delay, uint8_t rate) {
    outb(0x64, 0xF3);
    while ((inb(0x64) & 2));
    outb(0x60, (delay << 5) | rate);
}

void keyboard_handler(struct regs* r) {
    uint8_t scancode = inb(0x60);
    
    if (scancode & KEY_RELEASED) {
        scancode &= ~KEY_RELEASED;
        
        if (scancode == KEY_LSHIFT || scancode == KEY_RSHIFT) {
            modifiers &= ~1;
        } else if (scancode == KEY_LCTRL) {
            modifiers &= ~2;
        } else if (scancode == KEY_LALT) {
            modifiers &= ~4;
        }
    } else {
        if (scancode == KEY_LSHIFT || scancode == KEY_RSHIFT) {
            modifiers |= 1;
        } else if (scancode == KEY_LCTRL) {
            modifiers |= 2;
        } else if (scancode == KEY_LALT) {
            modifiers |= 4;
        } else if (scancode == KEY_CAPSLOCK) {
            caps_lock = !caps_lock;
            keyboard_set_leds(scroll_lock, num_lock, caps_lock);
        } else if (scancode == KEY_NUMLOCK) {
            num_lock = !num_lock;
            keyboard_set_leds(scroll_lock, num_lock, caps_lock);
        } else if (scancode == KEY_SCROLLLOCK) {
            scroll_lock = !scroll_lock;
            keyboard_set_leds(scroll_lock, num_lock, caps_lock);
        } else {
            char c = keyboard_scancode_to_ascii(scancode);
            if (c) {
                keyboard_buffer_put(c);
            }
        }
    }
    
    send_eoi(1);
}

void keyboard_wait(void) {
    while (!keyboard_available());
}

uint8_t keyboard_get_scancode(void) {
    return inb(0x60);
}

char keyboard_scancode_to_ascii(uint8_t scancode) {
    if (scancode >= sizeof(keyboard_map)) return 0;
    
    char c;
    if (modifiers & 1) {
        c = keyboard_map_shift[scancode];
    } else {
        c = keyboard_map[scancode];
    }
    
    if (caps_lock && c >= 'a' && c <= 'z') {
        if (modifiers & 1) {
            c = tolower(c);
        } else {
            c = toupper(c);
        }
    }
    
    return c;
}

uint8_t keyboard_get_modifiers(void) {
    return modifiers;
}

int keyboard_is_shift_pressed(void) {
    return (modifiers & 1) != 0;
}

int keyboard_is_ctrl_pressed(void) {
    return (modifiers & 2) != 0;
}

int keyboard_is_alt_pressed(void) {
    return (modifiers & 4) != 0;
}

int keyboard_is_capslock_on(void) {
    return caps_lock;
}

int keyboard_is_numlock_on(void) {
    return num_lock;
}

int keyboard_is_scrolllock_on(void) {
    return scroll_lock;
}