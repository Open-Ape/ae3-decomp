#include "common.h"

typedef struct Pair { s32 a; s32 b; } Pair;
typedef struct Body {
    u8 pad0[0x48C];
    s32 f48C;
    u8 pad490[0x840 - 0x490];
    s32 state;
    u8 pad844[0xC];
    _Bool flag;
} Body;
typedef struct Sub { u8 pad0[0xB4]; s32 fB4; } Sub;
typedef struct Obj {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[8];
    Sub *sub;
    Pair range;
    u8 pad38[8];
    u128 pos;
    u8 pad50[8];
    _Bool flag;
} Obj;

extern const Pair D_0070C300;
s128 func_0034526C(Body *);
void func_0058F918(Obj *, s32);
void func_00345520(Body *, f32);
s32 func_00351218(Obj *);

s32 func_0058F640(Obj *p)
{
    Body *b = p->body;
    u128 pos;
    _Bool flag;
    b->f48C = 0x10C0;
    pos = func_0034526C(b);
    flag = p->flag;
    p->pos = pos;
    b->flag = flag;
    func_0058F918(p, p->flag ? 6 : 0);
    b->state = 19;
    func_00345520(b, -234.0f);
    p->sub->fB4 = 0;
    p->range = D_0070C300;
    return func_00351218(p);
}
