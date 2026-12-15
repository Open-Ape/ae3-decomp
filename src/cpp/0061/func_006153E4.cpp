#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: v with its w lane set to 1.0f (the game's ppacw/prot3w/pcpyld helper, as in func_00347B5C) */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

struct Seg {
    u8 pad0[0x30];
    v4si from;
    v4si to;
    v4si color;
};
struct Owner {
    u8 pad0[0x58];
    Seg *seg;
    u8 pad5C[0x38];
    s32 a;
    s32 b;
};
struct Obj {
    u8 pad0[4];
    Owner *owner;
};

extern "C" {
void func_00254560(void *, s32);
void func_00253FBC(void *, s32, s32);
void func_002540E4(void *, v4si, v4si, v4si, f32);
void func_00254280(void *);
}

extern "C" s32 func_006153E4(Obj *p, void *ctx)
{
    Seg *s = p->owner->seg;
    func_00254560(ctx, 0);
    func_00253FBC(ctx, p->owner->a, p->owner->b);
    v4si from = s->from;
    v4si to = s->to;
    func_002540E4(ctx, SetW1(from), SetW1(to), s->color, 0.0f);
    func_00254280(ctx);
    return 1;
}
