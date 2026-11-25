//
// Created by compiler-imp on 23.11.2026.
//

#ifndef THANOS_CONTROLLER_H
#define THANOS_CONTROLLER_H

void sync();
void icw1_set();
void icw2_set();
void icw3_set();
void icw4_set();
void icw4_set_aeoi();
void clear_devices();
void set_timer();
void clear_timer();
void set_keyboard();
void clear_keyboard();
void send_eoi(int device_irq);
char read_key();

#endif //THANOS_CONTROLLER_H
