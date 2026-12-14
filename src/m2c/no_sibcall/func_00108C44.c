#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Splat(x) vector helper: an asm ppacw pair and a builtin ppacw */
static inline u128 Splat(f32 x)
{
    v4si pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

typedef struct {
    u128 q[5];
} M5;

typedef struct {
    M5 m;
    u128 v;
    u128 z;
    f32 f;
    s32 n;
    s32 k;
} Arg;

void func_00108B18(void *, Arg *);

static inline void SetM(Arg *a, M5 m)
{
    a->m = m;
}

static inline void Init(Arg *a, M5 m, u128 v, f32 f, s32 n)
{
    a->m = m;
    a->v = v;
    a->z = Splat(0.0f);
    a->f = f;
    a->n = n;
    a->k = 2;
}

void func_00108C44(void *a0, u128 v, s32 n, M5 m, f32 f)
{
    Arg arg;

    Init(&arg, m, v, f, n);
    func_00108B18(a0, &arg);
}
