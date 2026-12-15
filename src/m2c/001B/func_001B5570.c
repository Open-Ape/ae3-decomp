#include "common.h"

typedef struct Timer { u8 pad[0x74]; } Timer;

typedef struct S {
    u8 pad0[0x370];
    s32 active;
    u8 pad374[0x448 - 0x374];
    s32 unk448;
    u8 pad44C[8];
    Timer t454;
    u8 pad4C8[0x524 - 0x4C8];
    s32 unk524;
    u8 pad528[8];
    Timer t530;
    Timer t5A4;
    u8 pad618[0x6A8 - 0x618];
    u32 buttons;
    u8 pad6AC[0x6C8 - 0x6AC];
    u32 latched;
} S;

extern u8 D_00698E48[];
void func_0018B5E8(Timer *t, s32 v);
s32 func_0036F508(void *a, s32 b, s32 c);

s32 func_001B5570(S *s) {
    u32 b;
    s->unk448 = 0;
    func_0018B5E8(&s->t454, 1);
    s->unk524 = 0;
    func_0018B5E8(&s->t530, 1);
    func_0018B5E8(&s->t5A4, 1);
    if (s->active == 0) {
        return 4;
    }
    b = s->buttons;
    s->latched = b;
    if ((u8)(b & 1)) {
        return func_0036F508(D_00698E48, 0, 8) == 2 ? 4 : 1;
    }
    if (b & 2) {
        return func_0036F508(D_00698E48, 0, 5) == 2 ? 4 : 2;
    }
    return 0;
}
