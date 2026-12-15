#include "common.h"

typedef struct { u8 pad[0x40]; u128 q40; u8 pad2[0x20]; u128 q70; } B;
typedef struct { u8 pad[4]; B *b; u8 pad2[4]; s32 iC; f32 f10; u8 pad3[0xC]; u128 q20; } S;

void func_0017F3C0(S *p, s32 mode, f32 v) {
    p->iC = mode;
    switch (mode) {
    case 0:
        p->q20 = p->b->q40;
        break;
    case 1:
        p->q20 = p->b->q70;
        break;
    }
    p->f10 = v;
}
