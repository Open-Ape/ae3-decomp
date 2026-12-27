#include "common.h"

void MessagePipe_destruct();

/* Clears the message pipe of the genie as part of a derived class; nobody calls this copy. */
void MajinPipe_destruct_base(void *arg0) {
    MessagePipe_destruct(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
