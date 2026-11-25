//
// Created by compiler-imp on 24.11.2026.
//

#include <stdio.h>

#include "idt_initer.h"
#include "asmutils.h"
#include "controller.h"
#include "kernel_panic.h"
#include "pic_initer.h"
#include "handlers.h"

int timer_global;

void delay() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 50000; j++) {
            sync();
        }
        printf("%d ", i);
    }
    printf("\n");

}

void timer_handler_panic(context* ctx) {
    kernelpanic("Kernel panic: unhandled interrupt #%d at %x : %x\n"
                "\n"
                "Registers:\n"
                "EAX: %x, ECX: %x, EDX: %x, EBX: %x\n"
                "ESP: %x, EBP: %x, ESI: %x, EDI: %x\n"
                "DS: %x, ES: %x, FS: %x, GS: %x\n"
                "\n"
                "Error code:\n"
                "common error code, value: %x\n"
                "EFLAGS:\n"
                "value: %x\n",
                ctx->vector, ctx->cs, ctx->eip,
                ctx->eax, ctx->ecx, ctx->edx, ctx->ebx,
                ctx->esp, ctx->ebp, ctx->esi, ctx->edi,
                ctx->ds, ctx->es, ctx->fs, ctx->gs,
                ctx->error_code,
                ctx->eflags);
}

void timer_handler_print_inc(context* ctx) {
    printf("%d ", timer_global++);
}

void timer_handler_zero(context* ctx) {
    timer_global = 0;
}

void timer_handler_print_inc_eoi(context* ctx) {
    printf("%d ", timer_global++);
    send_eoi(SYSTEM_TIMER);
}

void timer_handler_print_inc_eoi_sti_loop(context* ctx) {
    printf("%d ", timer_global++);
    send_eoi(SYSTEM_TIMER);
    set_interrupt();
    endless_loop();
}

void timer_handler_print_n_eoi_sti_loop(context* ctx) {
    printf("%d ", timer_global++);
    if (timer_global < 100) {
        send_eoi(SYSTEM_TIMER);
        set_interrupt();
    }
    endless_loop();
}

void timer_handler_print_n_eoi_loop(context* ctx) {
    printf("%d ", timer_global++);
    if (timer_global < 100) {
        send_eoi(SYSTEM_TIMER);
    }
    endless_loop();
}

void timer_handler_print_n_sti_loop(context* ctx) {
    printf("%d ", timer_global++);
    if (timer_global < 100) {
        set_interrupt();
    }
    endless_loop();
}

void timer_handler_print_loop(context* ctx) {
    printf("%d ", timer_global);
    endless_loop();
}

void timer_handler_ultimate(context* ctx) {
    clear_timer();
    delay();
    set_interrupt();
    delay();
}






void keyboard_handler_panic(context* ctx) {
    kernelpanic("Kernel panic: unhandled interrupt #%d at %x : %x\n"
                "\n"
                "Registers:\n"
                "EAX: %x, ECX: %x, EDX: %x, EBX: %x\n"
                "ESP: %x, EBP: %x, ESI: %x, EDI: %x\n"
                "DS: %x, ES: %x, FS: %x, GS: %x\n"
                "\n"
                "Error code:\n"
                "common error code, value: %x\n"
                "EFLAGS:\n"
                "value: %x\n",
                ctx->vector, ctx->cs, ctx->eip,
                ctx->eax, ctx->ecx, ctx->edx, ctx->ebx,
                ctx->esp, ctx->ebp, ctx->esi, ctx->edi,
                ctx->ds, ctx->es, ctx->fs, ctx->gs,
                ctx->error_code,
                ctx->eflags);
}

void keyboard_handler_print(context* ctx) {
    char c = read_key();
    printf("%c ", c);
}

void keyboard_handler_print_loop(context* ctx) {
    char c = read_key();
    printf("%c ", c);
    endless_loop();
}

void keyboard_handler_print_sti_loop(context* ctx) {
    char c = read_key();
    printf("%c ", c);
    set_interrupt();
    endless_loop();
}

void keyboard_handler_print_eoi(context* ctx) {
    char c = read_key();
    printf("%c ", c);
    send_eoi(KEYBOARD);
}





void experiment1() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    set_interrupt();
    endless_loop();
}

void experiment2() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_panic);
    set_interrupt();
    endless_loop();
}

void experiment3() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(KEYBOARD, keyboard_handler_panic);
    set_interrupt();
    endless_loop();
}

void experiment4() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop();
}

void endless_loop5() {
    while(true) {
        printf("%d ", timer_global++);
    }
}

void experiment5() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_zero);
    set_interrupt();
    endless_loop5();
}

void experiment6() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop5();
}

void experiment7() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop();
}

void experiment8() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc_eoi);
    set_interrupt();
    endless_loop();
}

void experiment9() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc_eoi_sti_loop);
    set_interrupt();
    endless_loop();
}

void experiment10() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_n_eoi_sti_loop);
    set_interrupt();
    endless_loop();
}

void experiment11() {
    init_idt(TRAP_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_n_eoi_loop);
    set_interrupt();
    endless_loop();
}

void experiment12() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_n_sti_loop);
    set_interrupt();
    endless_loop();
}

void experiment13() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print);
    set_interrupt();
    endless_loop();
}

void experiment14() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print);
    set_interrupt();
    endless_loop();
}

void experiment15() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_loop);
    set_interrupt();
    endless_loop();
}

void experiment16() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_loop);
    set_interrupt();
    endless_loop();
}

void experiment17() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_sti_loop);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop();
}

void experiment18() {
    init_idt(TRAP_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_eoi);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_loop);
    set_interrupt();
    endless_loop();
}

void experiment19() {
    init_idt(TRAP_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_loop);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc_eoi);
    set_interrupt();
    endless_loop();
}

void experiment20() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_loop);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_ultimate);
    set_interrupt();
    endless_loop();
}