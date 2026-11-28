//
// Created by compiler-imp on 24.11.2026.
//

#include <stdio.h>

#include "idt_initer.h"
#include "asmutils.h"
#include "pic_initer.h"
#include "handlers.h"

//expected: nothing
void experiment1() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    set_interrupt();
    endless_loop();
}

//expected: correct kernel panic
//cause: properly setup pic
void experiment2() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_panic);
    set_interrupt();
    endless_loop();
}

//expected: kernel panic after typing
void experiment3() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(KEYBOARD, keyboard_handler_panic);
    set_interrupt();
    endless_loop();
}

//expected: slow printing of increasing global
//cause: we send eoi then print global then return to endless loop and then timer ticks again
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

//expected: fast printing with increment and zeroing global from time to time
//cause: we print globals in loop then comes timer that zeroes global and we return to loop or in random point in printf or vga driver
void experiment5() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_zero);
    set_interrupt();
    endless_loop5();
}

//expected: fast printing with increment with some bullshit
//cause: kinda simultanios printing from process and handler and change console
void experiment6() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop5();
}

//expected: print global once
//cause: we handle first timer tick and then dont send eoi => no interrupts generated
void experiment7() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop();
}

//expected: slow printing with increment
void experiment8() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc_eoi);
    set_interrupt();
    endless_loop();
}

//expected: UB (in my case it printed with increment then stopped)
//cause: handler1 prints then goes in loop
//eoi sent => generates new interrupt that comes in endless loop of first handler
//repeat => stack overflow!!
void experiment9() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc_eoi_sti_loop);
    set_interrupt();
    endless_loop();
}

//expected: print N numbers then stop
//cause: we print and set interrupt then go in loop
//then comes another timer handler and prints again
//if global >= N then we dont send eoi and dont set interrupt so we just go in endless loop
void experiment10() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_n_eoi_sti_loop);
    set_interrupt();
    endless_loop();
}

//expected: print N nums then stop
void experiment11() {
    init_idt(TRAP_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_n_eoi_loop);
    set_interrupt();
    endless_loop();
}

//expected: print N nums then stop
void experiment12() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_n_sti_loop);
    set_interrupt();
    endless_loop();
}

//expected: print symbol from 0x60 port (it prints right, istg)
void experiment13() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print);
    set_interrupt();
    endless_loop();
}

//expected: print symbols mixed with printing global with increment without artefacts
//cause: we dont send sti, so next interrupt comes only after previous ends and iret
void experiment14() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print);
    set_interrupt();
    endless_loop();
}

//expected: printing global then stoppage that won't interrupt even with keyboard
//after printing global we didn't call sti so we don't do anything with new interrupts
void experiment15() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_loop);
    set_interrupt();
    endless_loop();
}

//expected: print global with increment until key pressed then stoppage
//cause: we dont call sti and stick in endless loop after pressing key
void experiment16() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_loop);
    set_interrupt();
    endless_loop();
}

//expected: printing symbols mixed with printing globals (if press too much, then UB)
//cause: we call sti in keyboard handler so interrupts from timer still can come
void experiment17() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_sti_loop);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc);
    set_interrupt();
    endless_loop();
}

//expected: printing global then stoppage that can't be interrupted even after pressing key
//cause: eoi wasnt generated by timer => no keyboard interrupt and stoppage in endless loop
void experiment18() {
    init_idt(TRAP_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_eoi);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_loop);
    set_interrupt();
    endless_loop();
}

//expected: print of global then single print of symbol then only global
//cause: pressing key causes interrupt with no cli and eoi, then it comes in endless loop
//but timer still goes because he's cooler than keyboard
void experiment19() {
    init_idt(TRAP_GATE_TYPE);
    init_pic8259(false);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_loop);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_print_inc_eoi);
    set_interrupt();
    endless_loop();
}

//expected: fun
//cause: beans
void experiment20() {
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    pic8259_enable_device(KEYBOARD, keyboard_handler_print_loop);
    pic8259_enable_device(SYSTEM_TIMER, timer_handler_ultimate);
    set_interrupt();
    endless_loop();
}