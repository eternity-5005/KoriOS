#include "serial.h"
#include "io.h"
#include "string.h"

void serial_init(uint16_t port, uint32_t baud_rate) {
    uint16_t divisor = 115200 / baud_rate;
    
    outb(port + 1, 0x00);
    outb(port + 3, 0x80);
    outb(port + 0, divisor & 0xFF);
    outb(port + 1, (divisor >> 8) & 0xFF);
    outb(port + 3, 0x03);
    outb(port + 2, 0xC7);
    outb(port + 4, 0x0B);
}

int serial_received(uint16_t port) {
    return inb(port + 5) & 1;
}

char serial_read(uint16_t port) {
    while (!serial_received(port));
    return inb(port);
}

int serial_is_transmit_empty(uint16_t port) {
    return inb(port + 5) & 0x20;
}

void serial_write(uint16_t port, char c) {
    while (!serial_is_transmit_empty(port));
    outb(port, c);
}

void serial_write_string(uint16_t port, const char* str) {
    while (*str) {
        serial_write(port, *str++);
    }
}

void serial_write_buffer(uint16_t port, const char* buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        serial_write(port, buffer[i]);
    }
}

int serial_read_ready(uint16_t port) {
    return serial_received(port);
}

void serial_flush(uint16_t port) {
    while (serial_received(port)) {
        inb(port);
    }
}

void serial_set_baud_rate(uint16_t port, uint32_t baud_rate) {
    uint16_t divisor = 115200 / baud_rate;
    
    outb(port + 3, inb(port + 3) | 0x80);
    outb(port + 0, divisor & 0xFF);
    outb(port + 1, (divisor >> 8) & 0xFF);
    outb(port + 3, inb(port + 3) & ~0x80);
}

void serial_set_data_bits(uint16_t port, uint8_t bits) {
    uint8_t line = inb(port + 3);
    line = (line & ~0x03) | (bits - 5);
    outb(port + 3, line);
}

void serial_set_stop_bits(uint16_t port, uint8_t bits) {
    uint8_t line = inb(port + 3);
    if (bits == 2) {
        line |= 0x04;
    } else {
        line &= ~0x04;
    }
    outb(port + 3, line);
}

void serial_set_parity(uint16_t port, uint8_t parity) {
    uint8_t line = inb(port + 3);
    line &= ~0x38;
    
    switch (parity) {
        case 0: break;
        case 1: line |= 0x08; break;
        case 2: line |= 0x18; break;
        case 3: line |= 0x28; break;
    }
    
    outb(port + 3, line);
}

void serial_set_flow_control(uint16_t port, uint8_t flow) {
    uint8_t modem = inb(port + 4);
    
    if (flow & 1) {
        modem |= 0x02;
    } else {
        modem &= ~0x02;
    }
    
    if (flow & 2) {
        modem |= 0x20;
    } else {
        modem &= ~0x20;
    }
    
    outb(port + 4, modem);
}

void serial_enable_fifo(uint16_t port) {
    outb(port + 2, 0xC7);
}

void serial_disable_fifo(uint16_t port) {
    outb(port + 2, 0x00);
}

int serial_get_error(uint16_t port) {
    return inb(port + 5) & 0x0E;
}

void serial_clear_errors(uint16_t port) {
    inb(port + 5);
}