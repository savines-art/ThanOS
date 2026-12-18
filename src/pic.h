//
// Created by compiler-imp on 23.11.2026.
//

#ifndef THANOS_PIC_INITER_H
#define THANOS_PIC_INITER_H

#define SYSTEM_TIMER 0
#define KEYBOARD 1
#include "structures.h"

typedef void (*handler)(context* ctx);
void init_pic8259(bool auto_eoi_enabled);
void pic8259_enable_device(int device, handler handl);
void switch_device(int device_irq, bool enable);
void send_eoi(int device_irq);
char read_key();

#endif //THANOS_PIC_INITER_H
