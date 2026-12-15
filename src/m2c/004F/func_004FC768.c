#include "common.h"

extern u8 D_0073B98C;
extern f32 D_0073B990[6];

typedef struct {
    u8 pad[0xB4];
    f32 f[6];
} Obj;

void func_004FC768(Obj *self)
{
    if (D_0073B98C) {
        self->f[4] = D_0073B990[5];
        self->f[3] = D_0073B990[3];
        self->f[1] = D_0073B990[1];
        self->f[0] = D_0073B990[0];
        self->f[2] = D_0073B990[2];
        self->f[5] = D_0073B990[4];
    }
}
