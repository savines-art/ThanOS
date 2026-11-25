//
// Created by compiler-imp on 19.11.2026.
//

#ifndef THANOS_ASMUTILS_H
#define THANOS_ASMUTILS_H
#include "structures.h"

void endless_loop();
void clear_interrupt();
void set_interrupt();
void load_idt(idt_pseudo_descriptor* pseudo);

#endif //THANOS_ASMUTILS_H
