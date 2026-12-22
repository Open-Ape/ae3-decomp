#include "common.h"

typedef struct {
#ifdef VERSION_SCPS_15096
    u8 pad[0x50];
#else
    u8 pad[0x5C];
#endif
    s32 v5C;
} Inner;

typedef struct {
    Inner *inner;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 v10;
    s32 v14;
    _Bool b18;
} Ctx;

typedef struct {
    u8 a;
    s32 b;
    u8 c;
    u8 d;
    s32 e;
} Req;

extern Ctx *D_00649DB0;
extern void func_0020BC3C(s32, s32, f32);
extern s64 func_0024CEB0(void);
extern f32 func_00266E38(void);
extern void func_0026CF50(f32);
extern void func_0024CB38(Inner *);
extern void func_00284230(Req *);

void func_0027A590(void)
{
    Ctx *c;
    Req r;

    func_0020BC3C(D_00649DB0->x8, 0, 0.0f);
    c = D_00649DB0;
    if (c->inner == 0)
        return;
    c->v10 = func_0024CEB0();
    c->b18 = 0;
    c->v14 = c->inner->v5C;
    func_0026CF50(func_00266E38());
    func_0024CB38(c->inner);
    r.a = 0;
    r.b = 1;
    r.c = 0;
    r.d = 0;
    r.e = 0;
    func_00284230(&r);
}
