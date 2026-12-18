/* matching device: -fno-schedule-insns keeps the offset shift in the branch delay slot. */
#include "common.h"
#include "m2c_macros.h"

/* The count is at +4. Pairs of inclusive endpoints start at +0x18, stride 16. */
s32 func_005211D4(void *self, f32 value)
{
    /* matching device: separate the cursor from the count base, then reuse t7 for offsets. */
    register u8 *base asm("t7") = M2C_FIELD(self, u8 **, 0x80);
    register u8 *cursor asm("t6");
    register u32 offset asm("t7");
    asm("" : : "r"(base));
    asm("move %0,%1" : "=r"(cursor) : "r"(base));
    s32 index = 0;
    if (M2C_FIELD(base, s32 *, 4) > 0) {
        /* matching device: retain the initial shift before entering the loop. */
        asm("" : "+r"(index));
        offset = (u32)index * 16;
        for (;;) {
            /* matching device: keep the offset live until the entry address is in t4. */
            register u8 *entry asm("t4") = cursor + offset;
            asm("" : : "r"(offset));
            f32 low = M2C_FIELD(entry, f32 *, 0x18);
            if (value < low)
                return -1;
            if (low <= value && value <= M2C_FIELD(entry, f32 *, 0x1C))
                return index;
            s32 count = M2C_FIELD(cursor, s32 *, 4);
            if (++index >= count)
                break;
            offset = (u32)index * 16;
        }
    }
    return -1;
}
