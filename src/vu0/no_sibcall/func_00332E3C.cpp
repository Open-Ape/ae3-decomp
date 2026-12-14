#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

struct Node {
    u8 pad[0x30];
    u128 pos;
};

struct Obj {
    u8 pad[4];
    void *p4;
};

extern "C" {
void func_0033C35C(Obj *, s32);
Node *func_001652A8(void *);
v4sf func_003336D0(Obj *);
void *func_0033A430(void *);
void func_00234FEC(s32, void *, void *);
}

extern "C" void func_00332E3C(Obj *self)
{
    Node *n;

    func_0033C35C(self, 1);
    n = func_001652A8((u8 *)self + 0xE0);
    v4sf a = func_003336D0(self);
    v4sf p = __builtin_mips5900_vadd(15, a, F(MakeVec4(0.0f, 4.0f, 0.0f, 0.0f)), a);
    n->pos = Q(SetW((v4si)p, 1.0f));
    func_00234FEC(4, (u8 *)self + 0x90, func_0033A430(self->p4));
}
