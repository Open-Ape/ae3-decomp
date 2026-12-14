#include "common.h"

void func_00329374(void *, s32, s32);
void func_0034CB08(void *);

extern u8 D_006B22C0[];
extern f32 D_00635484;

typedef struct {
    u8 pad[0x132];
    _Bool busy;
    u8 pad133;
    s32 frames;
} Global;

extern Global *D_00697158;

void func_00590708(void **self)
{
    Global *g;
    *self = D_006B22C0;
    g = D_00697158;
    if (g != 0) {
        g->busy = 0;
        g->frames = (s32)(D_00635484 * 0x1.7fffeep0f * 0x1.11111p-6f);
        func_00329374(g, 0, 0);
    }
    func_0034CB08(self);
}

