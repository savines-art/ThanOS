#define DEBUG_MODE
#include "alloc_undead.h"
#include "assert.h"
#include "kernel_panic.h"
#include "memeutils.h"
#include "printing_utils.h"
#include "synonyms.h"
#include "idt_initer.h"
#include "asmutils.h"
#include "experiments.h"

void kernel_entry() {
    init_printer();

    experiment20();

    set_interrupt();
    endless_loop();
}