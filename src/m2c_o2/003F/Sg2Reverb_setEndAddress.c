#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry18;

extern Entry18 D_00746EC0[];

s32 DIntr(void);
s32 EIntr(void);

/* Sets field 8 of entry idx with interrupts disabled; returns the old value. */
s32 Sg2Reverb_setEndAddress(s32 idx, s32 val)
{
    s32 intr = DIntr();
    Entry18 *e = &D_00746EC0[idx];
    s32 old = e->unk8;
    e->unk8 = val;
    if (intr)
        EIntr();
    return old;
}
