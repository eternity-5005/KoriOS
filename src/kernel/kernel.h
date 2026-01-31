#ifndef KERNEL_H
#define KERNEL_H

#include "types.h"
#include "system.h"

void kernel_main(void);
void panic(const char* message);
void halt(void);

extern struct multiboot_info* mb_info;

#endif