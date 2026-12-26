//
// Created by compiler-imp on 23.11.2026.
//
#include "asmutils.h"
#include "structures.h"
#include "pic.h"
#include "handlers.h"

void icw1_set() {
    //0b00010001
    //;000
    //1 seting up 8259
    //0 level/edge triggered mode
    //0
    //0 if zero, then cascade
    //1 if set, then we set up additional flags
    pic_out(0x20, 0b00010001);
    sync();
    pic_out(0xA0, 0b00010001);
    sync();
}

void icw2_set() {
    pic_out(0x21, 0x20); //first vector for master io interrupts
    sync();
    pic_out(0xA1, 0x28); //first vector for slave io interrupts
    sync();
}

void icw3_set() {
    pic_out(0xA1, 2); //number of contact where slave will be connected
    sync();
    pic_out(0x21, 0b00000100); //mask: set bit is what contact is actually slave chip
    //(because you can have multiple slave chips)
    sync();
}

void icw4_set(bool auto_eoi) {
    //0b000000 0/1 1
    //000 reserved
    //000 fully nested mode
    //0 no aeoi
    //1 fully nested mode
    char value = auto_eoi ? 0b00000011 : 0b00000001;
    pic_out(0x21, value);
    sync();
    pic_out(0xA1, value);
    sync();
}

void clear_devices() {
    //0xFF mask for data port: if bit set, then interrupts ignored
    pic_out(0xA1, 0xFF);
    pic_out(0x21, 0xFF);
}

void switch_device(int device_irq, bool enable) {
    int port = device_irq < 8 ? 0x21 : 0xA1;
    if (device_irq >= 8) {
        device_irq -= 8;
    }
    unsigned char al = pic_in(port);
    unsigned char value = enable ? ~(1 << device_irq) : 1 << device_irq;
    al = enable ? al & value : al | value;
    pic_out(port, al);
}

void init_pic8259(bool auto_eoi_enabled) {
    icw1_set();
    icw2_set();
    icw3_set();
    icw4_set(auto_eoi_enabled);
    clear_devices();
}

void send_eoi(int device_irq) {
    if (device_irq >= 8) {
        pic_out(0xA0, 0x20);
    }
    pic_out(0x20, 0x20);
}

char read_key() {
    return pic_in(0x60);
}

void pic8259_enable_device(int device, handler handl) {
    if (device == SYSTEM_TIMER) {
        timer_handler = handl;
    } else if (device == KEYBOARD) {
        keyboard_handler = handl;
    }
    switch_device(device, true);
}