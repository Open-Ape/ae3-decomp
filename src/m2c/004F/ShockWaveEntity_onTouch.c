#include "common.h"

typedef struct {
    s32 a, b;
} Pair;

void func_004FBDBC(void *, Pair *);

typedef struct {
    u8 pad[0xA0];
    s32 current;
    u8 padA4[0x4C];
    u8 listA[0xC];
    u8 listB[1];
} ShockWaveEntity;

void ShockWaveEntity_onTouch(ShockWaveEntity *self, s32 a, s32 b, s32 mode)
{
    Pair p;
    if (a == self->current) {
        return;
    }
    if (mode == 0) {
        p.a = a;
        p.b = b;
        func_004FBDBC(self->listA, &p);
    }
    if (mode == 1) {
        p.a = a;
        p.b = b;
        func_004FBDBC(self->listB, &p);
    }
}
