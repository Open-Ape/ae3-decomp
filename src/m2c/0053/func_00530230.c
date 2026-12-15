#include "common.h"

extern s32 D_006923DC;

typedef struct {
    u64 v;
    u8 pad8[8];
} Slot;

typedef struct {
    u8 pad0[0x3D];
    u8 enabled;
    u8 pad3E[0x12];
    Slot slots[6];
} Obj;

s32 func_00530230(Obj *p)
{
    if (!p->enabled) {
        return 0;
    }
    if (D_006923DC < 0) {
        u64 max;
        /* matching device: pin the index and its initial zero */
        register s32 best asm("t4");
        s32 i;

        register s32 zero asm("t6") = 0;
        /* matching device: initialize the slot index from a register */
        __asm__("" : "+r"(zero));
        max = 0;
        best = zero;
        /* matching device: keep the index copy */
        __asm__("" : "+r"(best));
        for (i = 0; i < 6; i++) {
            Slot *s = p->slots;
            u64 v = s[i].v;
            if (max < v) {
                max = v;
                best = i;
            }
        }
        D_006923DC = best;
    }
    return D_006923DC;
}
