#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include "types.h"
#include "system.h"

void init_interrupts(void);
void init_idt(void);
void set_idt_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);
void load_idt(void);
void enable_interrupts(void);
void disable_interrupts(void);
void irq_install_handler(int irq, void (*handler)(struct regs* r));
void irq_uninstall_handler(int irq);
void exception_handler(struct regs* r);
void irq_handler(struct regs* r);
void syscall_handler(struct regs* r);
void register_interrupt(uint8_t num, void (*handler)(struct regs* r));
void unregister_interrupt(uint8_t num);
void send_eoi(uint8_t irq);
void interrupt_wait(void);
uint32_t save_interrupts(void);
void restore_interrupts(uint32_t flags);

#endif