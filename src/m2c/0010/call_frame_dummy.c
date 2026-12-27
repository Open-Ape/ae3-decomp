#include "common.h"

/* Empty shell that GCC start-up code uses to put a call to frame_dummy into the .init section; never called itself. */
void call_frame_dummy(void)
{
    /* matching device: retain the return-address save in the empty frame. */
    __asm__ volatile ("" : : : "$31");
}
