//
// Created by compiler-imp on 19.12.2026.
//
#include <stdlib.h>

#include "alloc_undead.h"
#include "asmutils.h"
#include "startup.h"
#include "structures.h"
#include "printing_utils.h"
#include "idt_initer.h"
#include "pic.h"
#include "experiments.h"
#include "handlers.h"
#include "kernel_panic.h"

user_process process;

void prepare_tss() {
    task_state_segment* tss = malloc_undead(sizeof(task_state_segment), 8);

    tss_descriptor.base_0_15 = (size_t) tss & 0x0000FFFF;
    tss_descriptor.base_16_23 = ((size_t) tss >> 16) & 0xFF;
    tss_descriptor.base_24_31 = ((size_t) tss >> 24) & 0xFF;
    tss->ss0 = 8;
    tss->esp0 = 0x7C00;
    tss->io_map_base_address = 0x68;

    load_tr(TSS_SEGMENT_SELECTOR);
}

void init() {
    init_printer();
    init_idt(INTERRUPT_GATE_TYPE);
    init_pic8259(true);
    //pic8259_enable_device(SYSTEM_TIMER, timer_handler_zero);
    prepare_tss();
    u32* esp = malloc_undead(4096, 16);
    process = experiment3;
    jump_to_userspace((u32) process, (u16) app_code_segment_selector, (u32) get_eflags(), ((u32) esp) + 4096 - 4, (u16) app_data_segment_selector);
}