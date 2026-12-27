#include "common.h"
#include "m2c_macros.h"

/* Ends the current piece of the skid mark, so that the next point is not joined to it; further calls change nothing. */
void SkidMark_interrupt(void **self)
{
    void *p = *self;
    if (M2C_FIELD(p, _Bool *, 8) == 0) {
        s32 *table = M2C_FIELD(p, s32 **, 0x18);
        u8 *tableBytes = (u8 *)table;
        s32 i = M2C_FIELD(p, s32 *, 4);
        *(s32 *)(tableBytes + (i << 2)) = 0;
        M2C_FIELD(p, _Bool *, 8) = 1;
        i = (M2C_FIELD(p, s32 *, 4) + 1) % M2C_FIELD(p, s32 *, 0);
        M2C_FIELD(p, s32 *, 4) = i;
        *(s32 *)(tableBytes + (i << 2)) = 0;
    }
}
