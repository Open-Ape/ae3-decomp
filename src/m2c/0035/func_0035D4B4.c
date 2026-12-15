#include "common.h"

typedef struct { u8 pad[9]; u8 b9; u8 pad2[2]; s32 fC; } T;
typedef struct { u8 pad[0x14]; T *f14; } S;
void func_00401120(s32);
void func_004014F8(s32, s32, s32, s32);
void func_004012E0(s32);

void func_0035D4B4(S *p, u8 on) {
    if (on) {
        func_00401120(p->f14->fC);
        func_004014F8(p->f14->fC, 2, 0, 0);
        func_004012E0(p->f14->fC);
    }
    p->f14->b9 = 1;
}
