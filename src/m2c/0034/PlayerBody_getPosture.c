#include "common.h"

typedef struct {
    u8 pad0[0x840];
    s32 mode;
    u8 pad844[0xC];
    u8 f850;
    u8 f851;
} Obj;

s32 PlayerBody_getPosture(Obj *o)
{
    s32 mode = o->mode;

    /* matching device: share the early return without folding the two mode tests. */
    if (mode == 1)
        goto returnTwo;
    if (mode == 2) {
    returnTwo:
        return 2;
    }
    if (mode == 10)
        return 1;
    if (o->f851 && mode != 11)
        return 1;
    if (!o->f850)
        return 0;
    /* matching device: keep the last nonzero return on its own branch. */
    __asm__("");
    return 1;
}
