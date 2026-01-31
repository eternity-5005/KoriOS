[BITS 32]
global start
extern kernel_main

section .multiboot
align 4
    dd 0x1BADB002
    dd 0x00000003
    dd -(0x1BADB002 + 0x00000003)

section .text
start:
    mov esp, stack_top
    
    lgdt [gdt_descriptor]
    
    jmp CODE_SEG:protected_mode

protected_mode:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    
    call init_memory
    
    call init_interrupts
    
    call kernel_main
    
    cli
    hlt

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .data
gdt_start:
    dq 0x0000000000000000
    
gdt_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10011010b
    db 11001111b
    db 0x00

gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start