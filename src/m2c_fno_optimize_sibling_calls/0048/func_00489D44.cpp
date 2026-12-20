#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the state and timer tests common to these handlers. */
struct Object {
    u8 pad[0x58];
    s32 state;
    u8 gap[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[4];
    const char *name;
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0x38];
    u8 active;
    u8 gap139[0x73];
    Object *child;
    u8 gap1B0[0x390];
    u8 a[0x620], b[0x1E0], c[0x200], d[0xC00], e[0x8B0], part[4];
};

extern "C" {
extern const char D_006C1FE8[];
void func_0010EFE0(void *, const char *);
void func_00104470(Object *, s32);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void *func_00107118(s32, void *, void *, s32, s32, s32);
void func_0010CD14(void *);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0048BF80(Object *, s32);
f32 func_001062DC(s128);
void **func_00113FD4();
/* The state decision compares the returned index to two. */
s32 func_00105C74(void **, s32, f32);
void func_001043E8(Object *, s32, u8);
void func_0048BC78(Object *);

/* matching device: -fno-optimize-sibling-calls keeps both exits on the same epilogue. */
void func_00489D44(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        func_0010EFE0(p->handle, D_006C1FE8);
        func_0010EFE0(p->child->handle, D_006C1FE8);
        func_00104470(p, 1);
        p->timer = 0.5f;
        func_0010CD64(p->a, 0.4f);
        func_0010CD64(p->b, 0.4f);
        func_0010D080(p->b, Pack(0.0f, 0.0f, 460.0f, 0.0f));
        func_0010CD14(func_00107118(0, p->c, p->d, 0, 0, 0));
        func_0010A73C(p->part, 0);
        func_0010A744(p->part, 0);
        break;
    case 1:
        func_0048BF80(p, 1);
        func_0010CD14(p->e);
        p->active = 1;
        func_00104470(p, 1);
        p->disabled = 1;
        p->name = D_006C1FE8;
        break;
    case 2: {
        /* matching device: keep the dispatch value live for the index comparison. */
        asm("" : "+r"(step), "+r"(p));
        f32 value = (s32)func_001062DC(p->pos);
        if (step == func_00105C74(func_00113FD4(), 0, value))
            func_001043E8(p, 14, 1);
        else
            func_0048BC78(p);
        break;
    }
    }
}
}
