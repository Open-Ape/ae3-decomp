#include "common.h"

void MessagePipe_destruct();

/* Destroys the message pipe of the genie with all messages that are still in it. */
void MajinPipe_destruct(void *arg0) {
    MessagePipe_destruct(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
