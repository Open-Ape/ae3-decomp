#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 Splat(f32 x)
{
    v4si pair;
    /* matching device: pack both scalar lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

struct Name {
    u128 a, b;
    Name() {}
};

union Bits {
    f32 f;
    s32 i;
};
static inline s32 FloatBits(f32 f)
{
    Bits b;
    b.f = f;
    return b.i;
}

extern "C" {
void Octaword_fromText(Name *, const char *s) throw();
s32 *func_002716BC(void);
void func_00371424(void *, const Name *, s32);
void func_003714F4(void *, const Name *, const Name *);
extern u8 D_006354D0;
extern char D_006ED2B8[], D_006ED2C8[], D_006ED2D8[], D_006ED2E8[], D_006ED300[], D_006ED318[], D_006ED330[],
    D_006ED338[], D_006ED348[], D_006ED358[], D_006ED368[], D_006ED370[], D_006ED388[], D_006ED3A0[], D_006ED3B0[];

static inline void Set(void *ctx, const Name *key, s32 v)
{
    /* matching device: set up the value before passing the key. */
    register void *receiver asm("a0") = ctx;
    register s32 value asm("a2") = v;
    __asm__("" : "+r"(receiver), "+r"(value) : : "a1");
    func_00371424(receiver, key, value);
}

void func_002705AC(void)
{
    Name first, second;
    void *ctx = func_002716BC();
    Octaword_fromText(&first, D_006ED2B8);
    Set(ctx, &first, 1);
    Octaword_fromText(&first, D_006ED2C8);
#ifdef VERSION_SCPS_15096
    Set(ctx, &first, 1);
#else
    /* matching device: keep the flag inversion at word width. */
    u32 flag = D_006354D0;
    __asm__("" : "+r"(flag));
    func_00371424(ctx, &first, (flag ^ 1U) & 1U);
#endif
    Octaword_fromText(&first, D_006ED2D8);
    Set(ctx, &first, 1);
    Octaword_fromText(&first, D_006ED2E8);
    Set(ctx, &first, 0);
    Octaword_fromText(&first, D_006ED300);
    func_00371424(ctx, &first, 1);
    Octaword_fromText(&first, D_006ED318);
    Octaword_fromText(&second, D_006ED330);
    func_003714F4(ctx, &first, &second);
    Octaword_fromText(&second, D_006ED338);
    func_00371424(ctx, &second, FloatBits(0.7f));
    Octaword_fromText(&second, D_006ED348);
    func_00371424(ctx, &second, FloatBits(0.7f));
    Octaword_fromText(&second, D_006ED358);
    Octaword_fromText(&first, D_006ED368);
    func_003714F4(ctx, &second, &first);
    Octaword_fromText(&second, D_006ED370);
    Set(ctx, &second, 0);
    Octaword_fromText(&second, D_006ED388);
    Set(ctx, &second, 0);
    Octaword_fromText(&second, D_006ED3A0);
    first.a = Splat(0.0f);
    first.b = 0;
    func_003714F4(ctx, &second, &first);
    Octaword_fromText(&second, D_006ED3B0);
    func_00371424(ctx, &second, FloatBits(1.0f));
}
}
