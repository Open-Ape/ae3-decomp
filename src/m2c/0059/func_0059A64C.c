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

void func_00350FA8(void *, void *);
void *func_00344DA0(void *);
Result *func_0031AF8C(void *, void *, s32, f32);

extern u8 D_0070E798[];

typedef struct {
    u8 pad[0x840];
    s32 f840;
} Body;

typedef struct {
    u8 pad[0x20];
    Body *body;
} Object;

void func_0059A64C(Object *self)
{
    u8 buf[0x60];
    u8 *tmp = buf + 0x30;
    void *m;
    self->body->f840 = 0x22;
    m = func_00344DA0(self->body);
    func_00350FA8(tmp, D_0070E798);
    func_0031AF8C(m, tmp, 0, 1.0f)->inner->f40 = 1;
}

