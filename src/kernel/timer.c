#include "timer.h"
#include "io.h"
#include "screen.h"
#include "string.h"

static uint32_t tick_count = 0;
static uint32_t timer_frequency = 100;
static uint64_t uptime_ms = 0;

static void (*timer_callbacks[16])(void) = {0};
static uint32_t callback_intervals[16] = {0};
static uint32_t callback_last[16] = {0};
static uint32_t callback_count = 0;

void init_timer(uint32_t frequency) {
    timer_frequency = frequency;
    
    uint32_t divisor = TIMER_FREQUENCY / frequency;
    
    outb(0x43, 0x36);
    outb(0x40, divisor & 0xFF);
    outb(0x40, (divisor >> 8) & 0xFF);
    
    irq_install_handler(IRQ0, timer_handler);
}

void timer_handler(struct regs* r) {
    tick_count++;
    uptime_ms += 1000 / timer_frequency;
    
    for (uint32_t i = 0; i < callback_count; i++) {
        if (timer_callbacks[i]) {
            if (tick_count - callback_last[i] >= callback_intervals[i]) {
                callback_last[i] = tick_count;
                timer_callbacks[i]();
            }
        }
    }
    
    send_eoi(0);
}

uint32_t get_tick_count(void) {
    return tick_count;
}

void sleep(uint32_t milliseconds) {
    uint32_t end = uptime_ms + milliseconds;
    while (uptime_ms < end);
}

uint64_t get_uptime(void) {
    return uptime_ms;
}

void timer_wait(uint32_t ticks) {
    uint32_t end = tick_count + ticks;
    while (tick_count < end);
}

void set_timer_frequency(uint32_t frequency) {
    init_timer(frequency);
}

uint32_t get_timer_frequency(void) {
    return timer_frequency;
}

void register_timer_callback(void (*callback)(void), uint32_t interval) {
    if (callback_count >= 16) return;
    
    timer_callbacks[callback_count] = callback;
    callback_intervals[callback_count] = interval;
    callback_last[callback_count] = tick_count;
    callback_count++;
}

void unregister_timer_callback(void (*callback)(void)) {
    for (uint32_t i = 0; i < callback_count; i++) {
        if (timer_callbacks[i] == callback) {
            timer_callbacks[i] = 0;
            break;
        }
    }
}

uint64_t get_high_precision_time(void) {
    uint64_t time = uptime_ms * 1000;
    
    outb(0x43, 0);
    uint32_t low = inb(0x40);
    uint32_t high = inb(0x40);
    
    uint32_t counter = (high << 8) | low;
    time += (TIMER_FREQUENCY - counter) * 1000 / TIMER_FREQUENCY;
    
    return time;
}

void calibrate_timer(void) {
    print_string("Timer calibration not implemented\n");
}

void timer_debug_info(void) {
    print_string("Timer info:\n");
    print_string("  Frequency: ");
    print_dec(timer_frequency);
    print_string(" Hz\n");
    print_string("  Ticks: ");
    print_dec(tick_count);
    print_string("\n");
    print_string("  Uptime: ");
    print_dec(uptime_ms / 1000);
    print_string(" seconds\n");
    print_string("  Callbacks: ");
    print_dec(callback_count);
    print_string("\n");
}