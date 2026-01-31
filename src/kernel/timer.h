#ifndef TIMER_H
#define TIMER_H

#include "types.h"

void init_timer(uint32_t frequency);
void timer_handler(struct regs* r);
uint32_t get_tick_count(void);
void sleep(uint32_t milliseconds);
uint64_t get_uptime(void);
void timer_wait(uint32_t ticks);
void set_timer_frequency(uint32_t frequency);
uint32_t get_timer_frequency(void);
void register_timer_callback(void (*callback)(void), uint32_t interval);
void unregister_timer_callback(void (*callback)(void));
uint64_t get_high_precision_time(void);
void calibrate_timer(void);
void timer_debug_info(void);

#endif