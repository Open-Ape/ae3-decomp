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
Result * func_0031AF8C(void *, void *, s32, f32);
void func_00351218(void *);

extern u8 D_00710888[];
extern Pair D_00710A48;

typedef struct {
    u8 pad[0x20];
    void *body;
    u8 pad24[0x2C - 0x24];
    Pair pair;
} Object;

void func_005AA6E8(Object *self)
{
    u8 tmp[0x30];
    void *body = self->body;
    func_00350FA8(tmp, D_00710888);
    {
        register Inner *in asm("$13") = func_0031AF8C(func_00344DA0(body), tmp, 0, 0x1.000000p0f)->inner; /* matching device: register pins */
        in->f40 = 1;
    }
    {
        register Pair *pp asm("$12") = &D_00710A48;
        register s32 a asm("$15") = D_00710A48.a;
        register s32 b asm("$14") = pp->b;
        self->pair.a = a;
        self->pair.b = b;
    }
    func_00351218(self);
}




