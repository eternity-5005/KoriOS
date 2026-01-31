#ifndef SYSTEM_H
#define SYSTEM_H

#include "types.h"
#include "constants.h"

struct regs {
    uint32_t gs, fs, es, ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, cs, eflags, useresp, ss;
};

struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t num;
    uint32_t size;
    uint32_t addr;
    uint32_t shndx;
    uint32_t mmap_length;
    uint32_t mmap_addr;
    uint32_t drives_length;
    uint32_t drives_addr;
    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;
    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;
    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;
};

struct memory_map_entry {
    uint32_t size;
    uint32_t base_low;
    uint32_t base_high;
    uint32_t length_low;
    uint32_t length_high;
    uint32_t type;
};

struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct tss_entry {
    uint32_t prev_tss;
    uint32_t esp0;
    uint32_t ss0;
    uint32_t esp1;
    uint32_t ss1;
    uint32_t esp2;
    uint32_t ss2;
    uint32_t cr3;
    uint32_t eip;
    uint32_t eflags;
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t ebx;
    uint32_t esp;
    uint32_t ebp;
    uint32_t esi;
    uint32_t edi;
    uint32_t es;
    uint32_t cs;
    uint32_t ss;
    uint32_t ds;
    uint32_t fs;
    uint32_t gs;
    uint32_t ldt;
    uint16_t trap;
    uint16_t iomap_base;
} __attribute__((packed));

struct paging_entry {
    uint32_t present : 1;
    uint32_t rw : 1;
    uint32_t user : 1;
    uint32_t write_through : 1;
    uint32_t cache_disable : 1;
    uint32_t accessed : 1;
    uint32_t dirty : 1;
    uint32_t page_size : 1;
    uint32_t global : 1;
    uint32_t available : 3;
    uint32_t frame : 20;
};

struct paging_table {
    struct paging_entry entries[1024];
};

struct paging_directory {
    struct paging_table* tables[1024];
    uint32_t tables_physical[1024];
    uint32_t physical_addr;
};

struct process_control_block {
    uint32_t pid;
    char name[32];
    uint32_t state;
    uint32_t esp;
    uint32_t eip;
    uint32_t page_directory;
    uint32_t stack_base;
    uint32_t heap_base;
    uint32_t entry_point;
    uint32_t parent_pid;
    uint32_t exit_code;
    uint32_t priority;
    uint32_t time_slice;
    uint32_t sleep_until;
    uint8_t fpu_state[512];
};

struct file_descriptor {
    uint32_t inode;
    uint32_t offset;
    uint32_t flags;
    uint32_t mode;
};

struct keyboard_event {
    uint8_t scancode;
    uint8_t ascii;
    uint8_t pressed;
    uint8_t modifier;
};

struct timer_event {
    uint32_t ticks;
    uint32_t frequency;
};

struct system_info {
    uint32_t total_memory;
    uint32_t free_memory;
    uint32_t used_memory;
    uint32_t kernel_memory;
    uint32_t process_count;
    uint32_t uptime_ticks;
    uint32_t cpu_usage;
    char kernel_version[32];
    char hostname[64];
};

#endif