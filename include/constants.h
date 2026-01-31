#ifndef CONSTANTS_H
#define CONSTANTS_H

#define VGA_MEMORY 0xB8000
#define KERNEL_START 0x100000
#define MEMORY_MAP_LOCATION 0x500

#define PIC1_COMMAND 0x20
#define PIC1_DATA 0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA 0xA1

#define PIC_EOI 0x20

#define IRQ0 32
#define IRQ1 33
#define IRQ2 34
#define IRQ3 35
#define IRQ4 36
#define IRQ5 37
#define IRQ6 38
#define IRQ7 39
#define IRQ8 40
#define IRQ9 41
#define IRQ10 42
#define IRQ11 43
#define IRQ12 44
#define IRQ13 45
#define IRQ14 46
#define IRQ15 47

#define IDT_FLAG_PRESENT 0x80
#define IDT_FLAG_DPL0 0x00
#define IDT_FLAG_DPL1 0x20
#define IDT_FLAG_DPL2 0x40
#define IDT_FLAG_DPL3 0x60
#define IDT_FLAG_STORAGE 0x10
#define IDT_FLAG_32BIT_INT 0x0E
#define IDT_FLAG_16BIT_INT 0x06
#define IDT_FLAG_TRAP_GATE 0x0F

#define GDT_CODE_SEGMENT 0x08
#define GDT_DATA_SEGMENT 0x10

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define TAB_SIZE 4

#define KEYBOARD_BUFFER_SIZE 256

#define TIMER_FREQUENCY 1193180

#define PAGE_SIZE 4096
#define KERNEL_HEAP_START 0x200000
#define KERNEL_HEAP_SIZE 0x100000

#define MAX_PATH_LENGTH 256
#define MAX_FILENAME_LENGTH 32

#define EOF -1
#define NULL 0

#define TRUE 1
#define FALSE 0

#define SUCCESS 0
#define ERROR -1
#define EINVAL -2
#define ENOMEM -3
#define EIO -4
#define ENOENT -5

#define O_RDONLY 0x0000
#define O_WRONLY 0x0001
#define O_RDWR 0x0002
#define O_CREAT 0x0100
#define O_TRUNC 0x0200
#define O_APPEND 0x0400

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define MAX_OPEN_FILES 64
#define MAX_PROCESSES 32
#define MAX_THREADS 128

#define SYSCALL_EXIT 0
#define SYSCALL_READ 1
#define SYSCALL_WRITE 2
#define SYSCALL_OPEN 3
#define SYSCALL_CLOSE 4
#define SYSCALL_EXEC 5
#define SYSCALL_FORK 6
#define SYSCALL_WAIT 7
#define SYSCALL_BRK 8

#define PROT_READ 0x1
#define PROT_WRITE 0x2
#define PROT_EXEC 0x4

#define MAP_PRIVATE 0x02
#define MAP_SHARED 0x01
#define MAP_ANONYMOUS 0x20
#define MAP_FIXED 0x10

#define S_IRUSR 0400
#define S_IWUSR 0200
#define S_IXUSR 0100
#define S_IRGRP 0040
#define S_IWGRP 0020
#define S_IXGRP 0010
#define S_IROTH 0004
#define S_IWOTH 0002
#define S_IXOTH 0001

#define S_IFMT 0170000
#define S_IFDIR 0040000
#define S_IFREG 0100000
#define S_IFLNK 0120000

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#define SERIAL_PORT_COM1 0x3F8
#define SERIAL_PORT_COM2 0x2F8

#define MULTIBOOT_MAGIC 0x1BADB002
#define MULTIBOOT_FLAGS 0x00000003

#define KERNEL_VERSION_MAJOR 0
#define KERNEL_VERSION_MINOR 1
#define KERNEL_VERSION_PATCH 0

#define KERNEL_NAME "Kori OS"

#endif