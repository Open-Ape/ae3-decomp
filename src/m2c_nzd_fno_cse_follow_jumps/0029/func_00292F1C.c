#include "common.h"

typedef struct {
    u8 pad[0x306];
    u8 used[1];
} Table;

extern Table D_00649910;

/* matching device: omit division checks and disable CSE across the two search directions. */
s32 func_00292F1C(s32 base, s32 n, s32 cur, s32 dir)
{
    Table *t = &D_00649910;
    s32 j;

    if (dir > 0) {
        /* matching device: hold the forward index in t6. */
        register s32 i asm("t6");
        for (i = 1; i < n; i++) {
            j = (cur + i) % n;
            if (j == 0)
                break;
            if (((Table *)(base + j + (s32)t))->used[0])
                return j;
        }
    } else {
        s32 i;
        s32 last = n - 1;
        for (i = last; i > 0; i--) {
            j = (cur + i) % n;
            if (j == last)
                goto out;
            if (((Table *)(base + j + (s32)t))->used[0])
                return j;
        }
        return cur;
    }
out:
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    return cur;
}
