/* matching device: --param max-pending-list-length=4 preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void *MotionPlayer_reset(void *);

/* Forgets all queued motions but keeps the running one to blend from; usually called right before a new motion is
 * queued. */
void *MotionPlayer_clearQueue(void *self)
{
    s128 *source;
    s128 first;
    s32 on;

    if (M2C_FIELD(self, s32 *, 0x144) >= 0) {
        source = M2C_FIELD(self, s128 **, 0x148);
        M2C_FIELD(self, void **, 0x140) = self;
        first = source[0];
        M2C_FIELD(self, s128 **, 0x148) = (s128 *)(self + 0x50);
        M2C_FIELD(self, s128 *, 0x00) = first;
        M2C_FIELD(self, s128 *, 0x10) = source[1];
        M2C_FIELD(self, s128 *, 0x20) = source[2];
        M2C_FIELD(self, s128 *, 0x30) = source[3];
        M2C_FIELD(self, s32 *, 0x14C) = 1;
        M2C_FIELD(self, s128 *, 0x40) = source[4];
        M2C_FIELD(self, s32 *, 0x144) = 0;
    } else {
        MotionPlayer_reset(self);
    }
    M2C_FIELD(self, s8 *, 0x151) = 0;
    on = M2C_FIELD(self, s8 *, 0x153) = 1;
    M2C_FIELD(self, s8 *, 0x150) = 1;
    return self;
}
