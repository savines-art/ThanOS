//
// Created by ko-artist on 11/2/26.
//

#ifndef THANOS_INTERRUPT_HANDLER_H
#define THANOS_INTERRUPT_HANDLER_H

#include "synonyms.h"
#define INTERRUPT_GATE_TYPE 0b110
#define TRAP_GATE_TYPE 0b111

void init_idt(u8 gate_type);

#endif //THANOS_INTERRUPT_HANDLER_H
