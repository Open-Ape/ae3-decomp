// func_001639D4: re-randomises an effect's emitter: clears the per-slot flags, then lerps the two 128-bit endpoints
// (f70->f80, f90->fA0) by randomVector(), masks the offset by the four enable bytes (1 - Vec4(flags) per lane),
// builds the matrix with func_0049E710 (returned by value into self->fE0) and picks a random range from fB8..fC4.
// f70/f90 are s128 (not v4sf): a vector-typed load has alias set 0 and would be held behind the fC0 store.
// The T_1639D4 local is declared where it is filled so its stack slot comes after the returned matrix temporary.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

typedef struct {
    s128 q[3];
} M3_1639D4;

typedef struct {
    f32 a;
    f32 b;
    void *p;
} T_1639D4;

typedef struct {
    u8 pad0[0x50];
    u8 f50[6];
    u8 b56;
    u8 pad57[0x5E - 0x57];
    u8 b5E;
    u8 pad5F[0x66 - 0x5F];
    u8 b66;
    u8 pad67[0x6E - 0x67];
    u8 b6E;
    u8 pad6F;
    s128 f70;
    v4sf f80;
    s128 f90;
    v4sf fA0;
    u8 fB0[6];
    u8 bB6;
    u8 padB7;
    f32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
} D_1639D4;

typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    u8 padC4[0xE0 - 0xC4];
    M3_1639D4 fE0;
    T_1639D4 f110;
    D_1639D4 *f11C;
    void *f120;
    u8 *f124;
} S_1639D4;

extern "C" {
s32 func_0049E720(void *);
s32 func_0015F5EC(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
M3_1639D4 func_0049E710(s128, v4sf, void *);
s32 func_00163E44(S_1639D4 *, f32);
s32 func_001643F4(S_1639D4 *);
s32 func_0049E830(void *, f32);
}

/* The Japanese version has no generators of its own for the effects: it draws from the shared ones. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern u8 D_00698E48[];
f32 func_0036F4D4(void *);
v4sf func_00359DE4();
}
static inline f32 randomUnit() { return func_0036F4D4(D_00698E48); }
static inline v4sf randomVector() { return func_00359DE4(); }
#else
extern "C" {
f32 func_00168DAC();
v4sf func_00168DF0();
}
static inline f32 randomUnit() { return func_00168DAC(); }
static inline v4sf randomVector() { return func_00168DF0(); }
#endif

static inline v4sf Vec4_1639D4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" void func_001639D4(S_1639D4 *self, u8 flag)
{
    s32 i;
    D_1639D4 *d, *settings;
    v4sf da, db, one, t, u, w;
    s128 a128, b128;
    f32 x, y, z;
    s32 c0, c1, c2, c3;
    void *p50;
    void *pB0;
    T_1639D4 *dst;

    if (flag) {
        func_0049E720(self->f120);
    }
    for (i = 0; i < func_0015F5EC(self->f11C); i++) {
        self->f124[i] = 0;
    }
    d = self->f11C;
    dst = &self->f110;
    self->fC0 = 0;
    a128 = d->f70;
    p50 = d->f50;
    da = __builtin_mips5900_vsub(15, d->f80, (v4sf)a128, da);
    da = __builtin_mips5900_vmul(15, da, randomVector(), da);
    b128 = d->f90;
    db = __builtin_mips5900_vsub(15, d->fA0, (v4sf)b128, db);
    a128 = (s128)__builtin_mips5900_vadd(15, (v4sf)a128, da, da);
    db = __builtin_mips5900_vmul(15, db, randomVector(), db);
    b128 = (s128)__builtin_mips5900_vadd(15, (v4sf)b128, db, db);
    c0 = d->b56 != 0;
    c1 = d->b5E != 0;
    c2 = d->b66 != 0;
    c3 = d->b6E != 0;
    one = Vec4_1639D4(1.0f, 1.0f, 1.0f, 1.0f);
    t = (v4sf)func_0044BD3C(c0, c1, c2, c3);
    t = __builtin_mips5900_vsub(15, one, t, t);
    u = __builtin_mips5900_vmul(15, (v4sf)a128, t, u);
    w = __builtin_mips5900_vsub(15, (v4sf)b128, u, w);
    self->fE0 = func_0049E710(a128, w, p50);
    /* matching device: a second pointer for the scalar range; sharing d takes one more saved register in the Japanese
       version. */
    settings = self->f11C;
    pB0 = settings->fB0;
    x = settings->fB8 + (settings->fBC - settings->fB8) * randomUnit();
    z = settings->fC0 + (settings->fC4 - settings->fC0) * randomUnit();
    if (settings->bB6) {
        y = z;
    } else {
        y = z - x;
    }
    T_1639D4 tmp;
    tmp.a = x;
    tmp.b = y;
    tmp.p = pB0;
    *dst = tmp;
    func_00163E44(self, 0.0f);
    func_001643F4(self);
    func_0049E830(self->f120, 0.0f);
}

