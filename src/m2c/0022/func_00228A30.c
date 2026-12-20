#include "common.h"

/* Entries have a 44-byte stride, with the flag index at offset 40. */
typedef struct Entry228A30 {
    u8 pad0[0x1C];
    s32 a;
    s32 b;
    u8 pad24[4];
    s32 id;
} Entry228A30;

typedef struct {
    s32 unk0;
    Entry228A30 *begin;
    Entry228A30 *end;
    Entry228A30 *capacity;
} List228A30;

extern u8 D_00649910[];
s32 func_002282B4(s32 arg);

s32 func_00228A30(List228A30 *list)
{
    u8 *t = D_00649910;
    s32 best = 0;
    u32 i;
    /* matching device: merge both exits in t7 before returning. */
    register s32 result asm("t7");

    i = 0;
    goto test;
    do {
        Entry228A30 *e = &list->begin[i];

        /* matching device: form the index plus base in that operand order. */
        if (((u8 *)((u32)e->id + (u32)t))[0x306] == 1) {
            if (best <= 0) {
                best = 3;
            }
        } else {
            if (func_002282B4(e->a)) {
                result = 2;
                goto done;
            }
            if (func_002282B4(e->b)) {
                best = 1;
            }
        }
        i++;
    test:
        ;
    } while (i < (u32)(list->end - list->begin));
    result = best;
done:
    return result;
}
