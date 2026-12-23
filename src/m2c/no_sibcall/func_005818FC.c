#include "common.h"

typedef struct {
    u8 pad[0x200];
    s32 i200;
    f32 f204;
    u8 pad1[0x210 - 0x208];
    u128 q210;
    u128 q220;
    u128 q230;
    f32 f240;
    f32 f244;
    u8 pad2[0x24C - 0x248];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad3[0x414 - 0x258];
    s32 i414;
    u8 pad4[0x48C - 0x418];
    s32 flags;
} Body;

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    void *vt;
    u8 pad[0x20 - 4];
    Body *body;
    u8 pad2[0x2C - 0x24];
    Pair pair;
} Obj;

extern Pair D_00709E90;
void func_0034683C(Body *);
s32 func_00351218(Obj *);

s32 func_005818FC(Obj *self)
{
    Body *b = self->body;

    b->q210 = 0;
    b->q230 = 0;
    b->f204 = 0;
    b->i414 = 2;
    b->flags |= 0x100;
    b->f24C = b->f204;
    b->f254 = b->f204;
    b->f250 = b->f204;
    b->f244 = b->f204;
    b->f240 = b->f204;
    b->q220 = 0;
    b->i200 = 0;
    func_0034683C(b);
    {
        s32 x = D_00709E90.a;
        s32 y = D_00709E90.b;

        self->pair.a = x;
        self->pair.b = y;
    }
    return func_00351218(self);
}
