#include "common.h"

typedef struct { u8 pad[0xC]; s32 fC; } T;
typedef struct { u8 pad[0x14]; T *f14; } S;
void func_0035CFCC(S *);
void func_004014F8(s32, s32, s32, s32);

void func_0035D658(S *p, u8 big) {
    func_0035CFCC(p);
    if (big) {
        func_004014F8(p->f14->fC, 0x20, 0, 0);
    } else {
        func_004014F8(p->f14->fC, 0x40, 0, 0);
    }
}
