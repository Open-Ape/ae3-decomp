/* Ends a blend between two vectors: the target becomes the current value and the running flag is cleared. */
#ifdef VERSION_SCPS_15096
#include "common.h"

typedef struct {
    s128 current; /* 0x00 */
    s128 target;  /* 0x10 */
    u8 running;   /* 0x20 */
} Blend;

void TextTint_finishFade(Blend **owner) {
    Blend *blend = *owner;

    blend->current = blend->target;
    blend->running = 0;
}
#endif
