//
// Created by ko-artist on 11/3/26.
//

#ifndef THANOS_UNIVERSAL_HANDLER_H
#define THANOS_UNIVERSAL_HANDLER_H

#include "structures.h"
#include "pic.h"

void delay();
void timer_handler_panic(context* ctx);
void timer_handler_print_inc(context* ctx);
void timer_handler_zero(context* ctx);
void timer_handler_print_inc_eoi(context* ctx);
void timer_handler_print_inc_eoi_sti_loop(context* ctx);
void timer_handler_print_n_eoi_sti_loop(context* ctx);
void timer_handler_print_n_eoi_loop(context* ctx);
void timer_handler_print_n_sti_loop(context* ctx);
void timer_handler_print_loop(context* ctx);
void timer_handler_ultimate(context* ctx);
void timer_handler_print_esp_loop(context* ctx);

void syscall_handler(context* ctx);

void keyboard_handler_panic(context* ctx);
void keyboard_handler_print(context* ctx);
void keyboard_handler_print_loop(context* ctx);
void keyboard_handler_print_sti_loop(context* ctx);
void keyboard_handler_print_eoi(context* ctx);


void universal_handler(context* ctx);
extern handler timer_handler;
extern handler keyboard_handler;
extern int timer_global;

#endif //THANOS_UNIVERSAL_HANDLER_H
