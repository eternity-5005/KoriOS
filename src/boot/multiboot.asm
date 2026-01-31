[BITS 32]

global multiboot_entry
extern kernel_main
extern mb_info

section .multiboot

multiboot_header:
    dd 0x1BADB002
    dd 0x00000003
    dd -(0x1BADB002 + 0x00000003)
    dd multiboot_header
    dd 0x100000
    dd 0
    dd 0
    dd multiboot_entry

section .text

multiboot_entry:
    mov esp, stack_top
    mov [mb_info], ebx
    call kernel_main
    cli
    hlt

section .bss

align 16
stack_bottom:
    resb 16384
stack_top: