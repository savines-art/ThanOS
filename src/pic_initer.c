//
// Created by compiler-imp on 23.11.2026.
//
#include "controller.h"
#include "structures.h"
#include "pic_initer.h"
#include "handlers.h"

void init_pic8259(_Bool auto_eoi_enabled) {
    icw1_set();
    icw2_set();
    icw3_set();
    if (auto_eoi_enabled) {
        icw4_set_aeoi();
    } else {
        icw4_set();
    }
    clear_devices();
}

void pic8259_enable_device(int device, handler handl) {
    if (device == SYSTEM_TIMER) {
        set_timer();
        timer_handler = handl;
    } else if (device == KEYBOARD) {
        set_keyboard();
        keyboard_handler = handl;
    }
}