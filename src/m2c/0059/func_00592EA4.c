#include "common.h"

typedef struct {
    s32 a, b;
} Pair;

typedef struct {
    u8 pad[0x40];
    s32 f40;
} Inner;

typedef struct {
    u8 pad[0x140];
    Inner *inner;
} Result;

s32 func_00350FA8(void *, void *);
void *func_00344DA0(void *);
Result *func_0031AF8C(void *, void *, s32, f32);

extern u8 D_0070CBF0[];
extern f32 D_00635484;

typedef struct {
    u8 pad[0x840];
    s32 f840;
} Body;

typedef struct {
    u8 pad[0x84];
    _Bool f84;
} Shadow;

typedef struct {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x144];
    Shadow *shadow;
    s32 frames;
} Object;

void func_00592EA4(Object *self)
{
    u8 buf[0x60];
    u8 *tmp = buf + 0x30;
    void *m;
    Result *r;
    self->body->f840 = 0x22;
    m = func_00344DA0(self->body);
    func_00350FA8(tmp, D_0070CBF0);
    r = func_0031AF8C(m, tmp, 0, 1.0f);
    r->inner->f40 = 1;
    self->shadow->f84 = 1;
    self->frames = (s32)(D_00635484 * 0x1.2ffffcp3f * 0x1.11111p-6f);
}

