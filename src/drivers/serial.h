#ifndef SERIAL_H
#define SERIAL_H

#include "types.h"

#define SERIAL_PORT_COM1 0x3F8
#define SERIAL_PORT_COM2 0x2F8
#define SERIAL_PORT_COM3 0x3E8
#define SERIAL_PORT_COM4 0x2E8

#define SERIAL_DATA_PORT(base) (base)
#define SERIAL_FIFO_COMMAND_PORT(base) (base + 2)
#define SERIAL_LINE_COMMAND_PORT(base) (base + 3)
#define SERIAL_MODEM_COMMAND_PORT(base) (base + 4)
#define SERIAL_LINE_STATUS_PORT(base) (base + 5)

#define SERIAL_LINE_ENABLE_DLAB 0x80

void serial_init(uint16_t port, uint32_t baud_rate);
int serial_received(uint16_t port);
char serial_read(uint16_t port);
int serial_is_transmit_empty(uint16_t port);
void serial_write(uint16_t port, char c);
void serial_write_string(uint16_t port, const char* str);
void serial_write_buffer(uint16_t port, const char* buffer, size_t size);
int serial_read_ready(uint16_t port);
void serial_flush(uint16_t port);
void serial_set_baud_rate(uint16_t port, uint32_t baud_rate);
void serial_set_data_bits(uint16_t port, uint8_t bits);
void serial_set_stop_bits(uint16_t port, uint8_t bits);
void serial_set_parity(uint16_t port, uint8_t parity);
void serial_set_flow_control(uint16_t port, uint8_t flow);
void serial_enable_fifo(uint16_t port);
void serial_disable_fifo(uint16_t port);
int serial_get_error(uint16_t port);
void serial_clear_errors(uint16_t port);

#endif