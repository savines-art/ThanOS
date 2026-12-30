//
// Created by compiler-imp on 22.12.2026.
//

#ifndef THANOS_STARTUP_H
#define THANOS_STARTUP_H

#define TSS_SEGMENT_SELECTOR 0b101000
#include "structures.h"

#define app_data_segment_selector 0b00011011

#define app_code_segment_selector 0b00100011

void init();
extern segment_descriptor tss_descriptor;

typedef void (*user_process)();

#endif //THANOS_STARTUP_H
