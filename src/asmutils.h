//
// Created by compiler-imp on 19.11.2026.
//

#ifndef THANOS_ASMUTILS_H
#define THANOS_ASMUTILS_H
#include "structures.h"
#include "stddef.h"

void endless_loop();
void clear_interrupt();
void set_interrupt();
void load_idt(idt_pseudo_descriptor* pseudo);
void sync();
void pic_out(int port, unsigned char value);
char pic_in(int port);
void load_tr(u16 segment_selector);
size_t get_eflags();
void jump_to_userspace(u32 eip, u16 cs, u32 eflags, u32 esp, u16 ss);
size_t get_esp();
void dirty();
void syscall(size_t n);

#endif //THANOS_ASMUTILS_H
