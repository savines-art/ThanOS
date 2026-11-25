//
// Created by compiler-imp on 23.11.2026.
//

#ifndef THANOS_PIC_INITER_H
#define THANOS_PIC_INITER_H

#define SYSTEM_TIMER 0
#define KEYBOARD 1

typedef void (*handler)(context* ctx);
void init_pic8259(_Bool auto_eoi_enabled);
void pic8259_enable_device(int device, handler handl);

#endif //THANOS_PIC_INITER_H
