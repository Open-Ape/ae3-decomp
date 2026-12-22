#include "common.h"

typedef struct {
    s32 pad0[4];
    s32 unk10;
    s32 pad14;
} Sg2Slot;

s32 DIntr(void);
s32 func_0043FBF0(void);
extern Sg2Slot D_00746EC0[];

s32 func_003F6698(s32 arg0, s32 arg1) {
    s32 old = DIntr();
    Sg2Slot *p = &D_00746EC0[arg0];
    s32 ret = p->unk10;
    p->unk10 = arg1;
    if (old) {
        func_0043FBF0();
    }
    return ret;
}
