#include "common.h"
extern u8 playerStatus[];

/* Whether the player owns at least one of the things that belong to an object of the gallery room; asked for its
 * decoration. */
s32 galleryItem_ownsAny(void *self)
{
    /* matching device: load the count into t7. */
    register s32 n asm("t7") = *(u16 *)((u8 *)self + 0x16);
    s32 total = 0;
    /* matching device: retain the zero test before copying the count. */
    __asm__("" : "+r"(n));
    if (n) {
        /* matching device: keep the loop limit in t2. */
        register s32 count asm("t2") = n;

        s32 base = *(u16 *)((u8 *)self + 0x14);
        u8 *bytes = playerStatus;
        s32 i = 0;
        do {
            s32 offset = i + base;

            u8 *p = (u8 *)(offset + (u32)bytes);
            /* matching device: finish the indexed address before the byte load. */
            asm("" : "+r"(p));
            if (p[0x306]) total++;
            i++;
        } while (i < count);
    }
    return total > 0;
}
