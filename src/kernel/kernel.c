#include "kernel.h"
#include "screen.h"
#include "string.h"
#include "memory.h"
#include "interrupts.h"
#include "keyboard.h"
#include "timer.h"

void kernel_main(void) {
    clear_screen();
    print_string("Kori OS v0.1\n");
    print_string("Initializing...\n");
    
    init_memory_manager();
    print_string("Memory manager initialized\n");
    
    init_interrupts();
    print_string("Interrupts initialized\n");
    
    init_timer(100); // 100 Hz
    print_string("Timer initialized\n");
    
    init_keyboard();
    print_string("Keyboard initialized\n");
    
    print_string("\nKori OS is running!\n");
    print_string("> ");
    
    while(1) {
        asm volatile("hlt");
    }
}