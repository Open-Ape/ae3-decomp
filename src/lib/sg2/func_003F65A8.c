#include "common.h"

typedef struct {
    s32 pad0[3];
    s16 unkC;
    s16 unkE;
    s32 unk10;
    s32 pad14;
} Sg2Slot;

s32 DIntr(void);
s32 func_0043FBF0(void);
extern Sg2Slot D_00746EC0[];

s32 func_003F65A8(s32 arg0, s16 arg1) {
    s32 old = DIntr();
    Sg2Slot *p = &D_00746EC0[arg0];
    s16 ret = p->unkC;
    p->unkC = arg1;
    p->unkE = arg1;
    if (old) {
        func_0043FBF0();
    }
    return ret;
}
