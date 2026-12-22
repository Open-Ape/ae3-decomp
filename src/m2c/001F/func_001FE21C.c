#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 u;
    f32 v;
    f32 x;
    f32 y;
    u8 pad18[0xC];
    f32 sx;
    u8 pad28[4];
    f32 sy;
} Sprite;

typedef struct {
    u8 pad0[0x85C];
    Sprite *sprite;
} Obj;

extern s32 D_00649DC4;
extern char D_006DDA68[];
extern char D_006DDA70[];
s32 func_0025B1E0(void *);
void func_0025B284(void *, s32);
void func_00288530(s32);
void func_00288498(s32, s32, s32);
s32 func_002885D8(s32, char *);
Sprite *func_002886C0(s32);
s32 func_00288684(s32, char *);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, s32);

void func_001FE21C(Obj *self, void *arg1)
{
    s32 st = func_0025B1E0(arg1);
    f32 k;
    Sprite *s;
    Sprite *b;
    s32 lt;

    if (st < 0)
        return;
    lt = st < 2;
    if (lt == 0)
        return;
    k = 0.002232142724f;
    func_00288530(0x21);
    func_00288498(0x21, 2, 2);
    func_002885D8(0x21, D_006DDA68);
    s = func_002886C0(0x21);
    {
        f32 zero = 0;
        self->sprite = s;
        s->u = zero;
        s->v = zero;
    }
    func_00288AB0(self->sprite, func_00288684(0x21, D_006DDA68), -1, -1);
    {
        Sprite *t = self->sprite;
        t->flags &= ~2;
#ifndef VERSION_SCPS_15096
        t->sx = t->sx * (f32)D_00649DC4 * k;
        t->sy = t->sy * (f32)D_00649DC4 * k;
#endif
        func_00288BD4(t, 0, 1);
    }
    func_002885D8(0x21, D_006DDA70);
    b = func_002886C0(0x21);
    func_00288AB0(b, func_002885D8(0x21, D_006DDA70), -1, -1);
#ifndef VERSION_SCPS_15096
    b->sx = b->sx * (f32)D_00649DC4 * k;
    b->sy = b->sy * (f32)D_00649DC4 * k;
#endif
    if (func_0025B1E0(arg1) == 0) {
#ifdef VERSION_SCPS_15096
        b->u = 28.0f;
        b->v = 208.0f;
    } else {
        b->u = 175.0f;
        b->v = 232.0f;
#else
        b->x = 0.0546875f;
        b->y = 0.4642856717f;
    } else {
        b->x = 0.341796875f;
        b->y = 0.5178570747f;
#endif
    }
    b->flags &= ~2;
    func_00288BD4(b, 0, 1);
    func_0025B284(arg1, 2);
}
