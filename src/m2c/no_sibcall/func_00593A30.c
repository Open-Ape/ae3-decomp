#include "common.h"

typedef struct {
    u8 pad[0x40];
    s32 f40;
} Inner;

typedef struct {
    u8 pad[0x140];
    Inner *inner;
} Result;

void func_00350FA8(void *, void *);
void *func_00344DA0(void *);
Result *func_0031AF8C(void *, void *, s32, f32);

extern u8 D_0070D1E8[];

typedef struct {
    u8 pad[0x20];
    void *body;
    u8 pad24[0x14C];
    f32 f170;
    f32 f174;
} Object;

void func_00593A30(Object *self)
{
    u8 tmp[0x30];
    register void *body asm("$17") = self->body; /* matching device: register pin */
    func_00350FA8(tmp, D_0070D1E8);
    func_0031AF8C(func_00344DA0(body), tmp, 2, 1.5f)->inner->f40 = 1;
    self->f170 = 14.0f;
    self->f174 = 18.1f;
}


