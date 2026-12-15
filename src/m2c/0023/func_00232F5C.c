#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 u;
    f32 v;
    u8 pad10[0x50];
    u16 w60, h62;
    u8 pad64[0x3C];
    u16 wA0, hA2;
} Sprite;

extern u8 D_006E83A8[];
s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
void func_00288498(s32, s32, s32);
Sprite *func_002886C0(s32);
void func_002885D8(s32, void *);
s32 func_00288684(s32, void *);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288BD4(Sprite *, s32, s32);

void func_00232F5C(u8 *arg0, void *arg1)
{
    Sprite *s;
    s32 st = func_0025B1E0(arg1);
    f32 one = 1.0f;

    switch (st) {
    case 0: {
        f32 zero = 0;
        func_00288498(0x21, 8, 8);
        s = func_002886C0(0x21);
        *(Sprite **)(arg0 + 0xA54) = s;
        s->u = zero;
        s->v = zero;
        func_002885D8(0x21, D_006E83A8);
        func_00288AB0(*(Sprite **)(arg0 + 0xA54), func_00288684(0x21, D_006E83A8), -1, -1);
        ((u8 *)*(Sprite **)(arg0 + 0xA54))[0x85] = 4;
        func_002889A8(*(Sprite **)(arg0 + 0xA54), zero, zero, 1.6f, 1.6f);
        {
        Sprite *t = *(Sprite **)(arg0 + 0xA54);
        t->wA0 = t->w60;
        t->hA2 = t->h62;
        t->flags = (t->flags | 0x40000) & ~2;
        func_00288BD4(t, 0, 1);
        }
        func_0025B2AC(arg1);
        return;
    }
    case 1: {
        Sprite *p = *(Sprite **)(arg0 + 0xA54);
        p->u = p->u - one;
        p->v = p->v - one;
        if (p->u < -128.0f) {
            p->u = p->u + 128.0f;
            p->v = p->v + 128.0f;
        }
        return;
    }
    case 2:
        return;
    }
}
