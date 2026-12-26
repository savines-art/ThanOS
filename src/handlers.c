//
// Created by ko-artist on 11/1/26.
//
#include "kernel_panic.h"
#include "printing_utils.h"
#include "asmutils.h"
#include "pic.h"
#include <stddef.h>

handler timer_handler;
handler keyboard_handler;

size_t timer_global;

//long delay so you could press a key
void delay() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 50; j++) {
            sync();
        }
    }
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
    switch_device(SYSTEM_TIMER, false);
    delay();
    set_interrupt();
    delay();
}

void timer_handler_print_esp_loop(context* ctx) {
    printf("%x ", get_esp());
    endless_loop();
}

void syscall_handler(context* ctx) {
    printf("%x ", ctx->eax);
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

void universal_handler(context* ctx) {
    if (ctx->vector == 32) {
        timer_handler(ctx);
        return;
    }
    if (ctx->vector == 33) {
        keyboard_handler(ctx);
        return;
    }
    if (ctx->vector == 0x30) {
        syscall_handler(ctx);
        return;
    }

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
