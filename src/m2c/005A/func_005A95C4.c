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
s32 func_00351218(void *);
void func_00345520(void *, f32);

extern u8 D_00710888[];
extern Pair D_00710880;

typedef struct {
    u8 pad[0x240];
    f32 f240, f244;
    u8 pad248[4];
    f32 f24C, f250, f254;
} Body;

typedef struct {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Pair pair;
} Object;

s32 func_005A95C4(Object *self)
{
    u8 tmp[0x30];
    Body *body = self->body;
    f32 zero = 0.0f;
    body->f24C = zero;
    body->f254 = zero;
    body->f250 = zero;
    body->f244 = zero;
    body->f240 = zero;
    func_00345520(body, -624.0f);
    func_00350FA8(tmp, D_00710888);
    {
        register Inner *in asm("$13") = func_0031AF8C(func_00344DA0(body), tmp, 2, 1.0f)->inner; /* matching device: register pins */
        in->f40 = 1;
    }
    {
        register Pair *pp asm("$12") = &D_00710880;
        register s32 a asm("$15") = D_00710880.a;
        register s32 b asm("$14") = pp->b;
        self->pair.a = a;
        self->pair.b = b;
    }
    return func_00351218(self);
}

