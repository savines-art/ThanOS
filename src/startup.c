//
// Created by compiler-imp on 19.12.2026.
//
#include "printing_utils.h"
#include "idt_initer.h"
#include "pic.h"

void init() {
    init_printer();
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
}