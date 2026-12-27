#include "common.h"

/* Inferred from the kind comparison and the three byte tests. */
typedef struct {
    u8 pad0[4];
    u8 blocked;
    u8 pad5[3];
    s32 kind;
    u8 restrictKind;
    u8 padD[11];
    u8 enabled;
} Filter;

s32 monkeyEvent_canHappen(const Filter *filter, u8 skip, s32 kind)
{
    s32 ok = 0;
    s32 required = filter->kind;

    if (required && required != kind)
        return ok;
    if (filter->restrictKind && (kind == 2 || kind == 3))
        return ok;
    if (!filter->enabled)
        return ok;

    if (skip) {
        ok = 1;
    } else {
        if (filter->blocked)
            return ok;
        /* matching device: leave the delay slot empty on the last rejection. */
        asm("");
        ok = 1;
    }
    return ok;
}
