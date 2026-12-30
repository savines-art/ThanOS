//
// Created by compiler-imp on 24.11.2026.
//

#include <stdio.h>

#include "idt_initer.h"
#include "asmutils.h"
#include "pic.h"
#include "handlers.h"
#include "kernel_panic.h"
extern segment_descriptor kernel_data_segment_descriptor;
extern segment_descriptor kernel_code_segment_descriptor;

void experiment1() {

    endless_loop();
}

void experiment2() {
    printf("big booty\n");
    endless_loop();
}

void experiment3() {
    while (true) {
        printf("%d ", timer_global);
        timer_global++;
    }
}

void experiment4() {
    size_t esp = get_esp();
    printf("%x\n", esp);
    endless_loop();
}

void experiment5() {
    //clear_interrupt();
    //set_interrupt();
    //load_idt((idt_pseudo_descriptor*)1);
    //load_tr(1);
    //pic_in(0x21);
    dirty();
    endless_loop();
}

void experiment6() {
    while(true) {
        printf("%d ", timer_global);
        timer_global++;
    }
}

void experiment7() {
    while(true) {
        printf("%d ", timer_global);
        timer_global++;
    }
}

void experiment8() {
    timer_global++;
    while(true) {
        printf("%d ", timer_global);
        timer_global++;
    }
}

void experiment9() {
    kernel_code_segment_descriptor.P = 0;
    endless_loop();
}

void experiment10() {
    while(true) {
        syscall(timer_global);
        timer_global++;
    }
}