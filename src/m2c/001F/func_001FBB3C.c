#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 u;
    f32 v;
    u8 pad10[0x14];
    f32 sx;
    u8 pad28[4];
    f32 sy;
} Sprite;

typedef struct {
    u8 pad0[0xA54];
    Sprite *sprite;
} Obj;

extern s32 D_00649DC4;
extern char D_006DD608[];
extern char D_006DD610[];
s32 func_0025B1E0(void *);
void func_0025B284(void *, s32);
void func_00288530(s32);
_Bool func_00288498(s32, s32, s32);
s32 func_002885D8(s32, char *);
Sprite *func_002886C0(s32);
s32 func_00288684(s32, char *);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, s32);

void func_001FBB3C(Obj *self_, void *arg1)
{
    register Obj *self asm("s0") = self_; /* matching device: register pin */
    s32 st = func_0025B1E0(arg1);
    f32 k;
    s32 tex;
    Sprite *s;

    s32 lt;

    if (st < 0)
        return;
    lt = st < 2;
    if (lt == 0)
        return;
    k = 0.002232142724f;
    func_00288530(0x21);
    func_00288498(0x21, 0x10, 0x20);
    tex = func_002885D8(0x21, D_006DD608);
    s = func_002886C0(0x21);
    {
        f32 zero = 0;
        self->sprite = s;
        s->u = zero;
        s->v = zero;
    }
    func_00288AB0(s, tex, -1, -1);
    {
        Sprite *t = self->sprite;
        t->flags &= ~2;
#ifndef VERSION_SCPS_15096
        t->sx = t->sx * (f32)D_00649DC4 * k;
        t->sy = t->sy * (f32)D_00649DC4 * k;
#endif
        func_00288BD4(t, 0, 1);
    }
    if (func_0025B1E0(arg1) == 1) {
        func_002885D8(0x21, D_006DD610);
        Sprite *spr = func_002886C0(0x21);
        spr->u = 175.0f;
        spr->v = 232.0f;
        s32 texture = func_00288684(0x21, D_006DD610);
        /* matching device: preserve argument preparation order. */
        register Sprite * a asm("a0") = spr;
        register s32 b asm("a1") = texture;
        __asm__("" : "+r"(b) : "r"(a));
        func_00288AB0(a, b, -1, -1);
        spr->flags &= ~2;
#ifndef VERSION_SCPS_15096
        spr->sx = spr->sx * (f32)D_00649DC4 * k;
        spr->sy = spr->sy * (f32)D_00649DC4 * k;
#endif
        func_00288BD4(spr, 0, 1);
    }
    func_0025B284(arg1, 2);
}
