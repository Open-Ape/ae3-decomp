#include "common.h"

typedef struct Timer {
    s32 f0;
    s32 f4;
    f32 f8;
    u8 fC;
} Timer;
typedef struct Body {
    u8 pad0[0x300];
    Timer timer;
} Body;
typedef struct Obj {
    u8 pad0[0x14];
    Body *body;
    u8 pad18[0x28];
    _Bool reverse;
} Obj;

f32 func_0037A6E4(f32 *);
void func_0037A6DC(f32 *, f32);

void func_005D6128(Obj *p)
{
    Body *b = p->body;
    Timer *tm;
    u8 rev = p->reverse;
    b->timer.fC = 1;
    b->timer.f4 = 0;
    tm = &b->timer;
    if (!rev) {
        f32 t;
        func_0037A6DC(&t, func_0037A6E4((f32 *)tm) + 1.0f);
        b->timer.f8 = t;
    } else {
        f32 t;
        func_0037A6DC(&t, func_0037A6E4((f32 *)tm) - 1.0f);
        b->timer.f8 = t;
    }
}
