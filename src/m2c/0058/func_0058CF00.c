#include "common.h"

typedef struct {
    s32 a, b;
} Pair;

void func_00350FA8(void *, void *);
void *func_00344DA0(void *);
s32 func_0031AF8C(void *, void *, s32, f32);
s32 func_00351218(void *);

extern u8 D_0070BB70[];
extern Pair D_0070BB68;

typedef struct {
    u8 pad[0x20];
    void *body;
    u8 pad24[0xC];
    Pair pair;
} Object;

s32 func_0058CF00(Object *self)
{
    u8 tmp[0x30];
    void *body = self->body;
    func_00350FA8(tmp, D_0070BB70);
    {
        void *x = func_00344DA0(body);
        func_0031AF8C(x, tmp, 2, 1.0f);
    }
    {
        s32 a = D_0070BB68.a;
        s32 b = D_0070BB68.b;
        self->pair.a = a;
        self->pair.b = b;
    }
    return func_00351218(self);
}


