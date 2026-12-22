#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void func_00168838(f32, f32);
void func_00168888(f32, f32);
void func_00168968(f32, f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00343800(void *);
s32 func_00349E7C();
s32 func_0034AB70();
s32 func_0034AC24(void);
void func_0034AC38(void);
void func_0034AC78(void *, s32);
s32 func_0034B504(f32);
M2C_UNK func_0034DD10();
f32 func_003502D8(f32, f32);
int func_00350988(void);
_Bool func_003510C4(s32);
_Bool func_00351130(void);
s32 func_00351218();
s32 func_0036F508(void *, s32, s32);
f32 func_0036F548(M2C_UNK *, f32, f32);
extern f32 D_00635484;
extern f32 D_00635488;
extern s32 D_00697224;
extern M2C_UNK D_00698E48;
typedef struct { s32 a, b; } Pair;
extern Pair D_00712BC8;
extern M2C_UNK func_0057F63C;

/* matching device: move a packed float lane without numeric conversion. */
static inline f32 low(s128 v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: use the EE scalar minimum. */
static inline f32 minf(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: keep the truncated quotient in the FPU. */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
typedef float VuFloats __attribute__((vector_size(16)));
static inline f32 Random(f32 low, f32 high)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one __asm__("vf0");
    register VuFloats r __asm__("vf1");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
/* The draw alone; its low word is taken out later. */
static inline VuFloats Draw(void)
{
    /* matching device: as in Random. */
    register VuFloats one __asm__("vf0");
    register VuFloats r __asm__("vf1");
    __asm__ volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    return r;
}
static inline f32 Between(VuFloats draw, f32 low, f32 high)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(draw));
    return x * (high - low) + low;
}
/* The second of two draws in a row uses the next register. */
static inline f32 RandomNext(f32 low, f32 high)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one __asm__("vf0");
    register VuFloats r __asm__("vf2");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
#define RANDOM_NEXT(low, high) RandomNext(low, high)
#define RANDOM(low, high) Random(low, high)
#else
#define RANDOM(low, high) func_0036F548(&D_00698E48, low, high)
#define RANDOM_NEXT(low, high) RANDOM(low, high)
#endif

void func_0034D3DC(void *self)
{
    s32 mode;
    M2C_UNK *entry;
    f32 duration;
    f32 angle;
    f32 negative;
    f32 positive;
    f32 wrapped;
    /* matching device: retain the scale in f20 across calls. */
    register f32 factor asm("$f20");
    f32 zero;
    f32 one;
    f32 x, z;
    s128 v;
    f32 *heading;
    s32 belowTwo;
    s32 belowFour;
    void *list;
    void *motion;
    void *state;
    void *owner;

    state = self;
    owner = M2C_FIELD(self, void **, 0x20);
    M2C_FIELD(owner, s32 *, 0x48C) = (s32) (M2C_FIELD(owner, s32 *, 0x48C) | 0x100);
    func_0034DD10();
    list = M2C_FIELD(owner, void **, 0x40C);
    entry = *(M2C_UNK **)((M2C_FIELD(list, s32 *, 0x1C) * 4) + M2C_FIELD(list, s32 *, 4));
    M2C_FIELD(entry, s32 *, 0x7C) = M2C_FIELD(state, s32 *, 0x180);
    func_0034AC78(entry, 0);
    if ((M2C_FIELD(M2C_FIELD(entry, void **, 0), s32 (**)(M2C_UNK *), 0x14)(entry) & 0xFF) &&
        !(M2C_FIELD(owner, s32 *, 0x470) & 0x200) && (func_0034AB70() == 0) && (func_00350988() == 0)) {
        belowTwo = func_0034AC24() < 2;
        belowFour = func_0034AC24() < 4;
        s32 status = func_00351130();
        /* matching device: compare the boolean result as a signed word. */
        __asm__("" : "+r"(status));
        if (((status <= 0) || (belowTwo != 0)) &&
            (func_0034B504(M2C_FIELD(M2C_FIELD(entry, void **, 0), f32 (**)(M2C_UNK *), 0x18)(entry)) != 0)) {
            M2C_FIELD(state, s32 *, 0x180) = 3;
            M2C_FIELD(entry, s32 *, 0x7C) = 3;
            func_003510C4(6);
        }
        func_0034AC38();
        if (belowFour != 0) {
            s32 next = D_00697224 + 1;
            s32 result = next % 4;
            D_00697224 = result;
        }
    } else {
        D_00697224 = 0;
    }
    zero = 0.0f;
#ifdef VERSION_SCPS_15096
    motion = (void *)func_00349E7C(owner + 0x3D0);
    M2C_FIELD(motion, f32 *, 0xC) = zero;
    M2C_FIELD(motion, f32 *, 0x14) = zero;
    M2C_FIELD(motion, f32 *, 0x10) = zero;
    M2C_FIELD(motion, f32 *, 4) = zero;
    M2C_FIELD(motion, f32 *, 0) = zero;
    duration = RANDOM(0.35f, 0.55f);
    f32 scale = D_00635488 * 20.0f;
    /* matching device: the initial clear precedes the clamped store. */
    M2C_FIELD(state, volatile f32 *, 0x128) = zero;
    M2C_FIELD(state, f32 *, 0x134) = zero;
    M2C_FIELD(state, f32 *, 0x138) = zero;
    M2C_FIELD(state, f32 *, 0x12C) = scale;
    M2C_FIELD(state, f32 *, 0x128) = minf(zero, scale);
    M2C_FIELD(state, M2C_UNK **, 0x130) = &func_0057F63C;
    M2C_FIELD(state, f32 *, 0x13C) = duration;
#else
    factor = 20.0f;
    heading = (f32 *)(state + 0x54);
    motion = (void *)func_00349E7C(owner + 0x3D0);
    M2C_FIELD(motion, f32 *, 0xC) = zero;
    M2C_FIELD(motion, f32 *, 0x14) = zero;
    one = 1.0f;
    M2C_FIELD(motion, f32 *, 0x10) = zero;
    M2C_FIELD(motion, f32 *, 4) = zero;
    M2C_FIELD(motion, f32 *, 0) = zero;
    duration = RANDOM(0.35f, 0.55f);
    f32 scale = D_00635488 * factor;
    /* matching device: the initial clear precedes the clamped store. */
    M2C_FIELD(state, volatile f32 *, 0x128) = zero;
    M2C_FIELD(state, f32 *, 0x128) = minf(zero, scale);
    M2C_FIELD(state, f32 *, 0x12C) = scale;
    M2C_FIELD(state, M2C_UNK **, 0x130) = &func_0057F63C;
    M2C_FIELD(state, f32 *, 0x13C) = duration;
    M2C_FIELD(state, f32 *, 0x134) = zero;
    M2C_FIELD(state, f32 *, 0x138) = zero;
#endif
    M2C_FIELD(state, f32 *, 0x58) = (f32) ((func_0036F508(&D_00698E48, 0, 2) * 2) - 1);
    M2C_FIELD(state, f32 *, 0x60) = RANDOM(35.0f, 80.0f);
#ifdef VERSION_SCPS_15096
    M2C_FIELD(state, f32 *, 0x64) = RANDOM(1.0f, 20.0f);
    heading = (f32 *)(state + 0x54);
    v = M2C_FIELD(owner, s128 *, 0xE0);
    M2C_FIELD(state, s32 *, 0x6C) = 0;
    /* matching device: the draw stays in its register. */
    register VuFloats draw __asm__("vf1") = Draw();
    /* matching device: low(v), after the draw. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v), "j"(draw));
    v = m2c_ee_pcpyud(v, 0);
    /* matching device: take the draw out of its register after the first component. */
    __asm__("" : "+j"(draw) : "f"(x));
    factor = Between(draw, -1.0f, 1.0f);
    z = low(v);
    factor *= 1.745329f;
    angle = factor + func_003502D8(-z, -x);
#else
    /* matching device: use the saved scale for the upper bound. */
    __asm__("" : "+f"(factor));
    M2C_FIELD(state, f32 *, 0x64) = RANDOM(one, factor);
    v = M2C_FIELD(owner, s128 *, 0xE0);
    M2C_FIELD(state, s32 *, 0x6C) = 0;
    factor = RANDOM(-1.0f, one);
    x = low(v);
    v = m2c_ee_pcpyud(v, 0);
    z = low(v);
    factor *= 1.745329f;
    angle = factor + func_003502D8(-z, -x);
#endif
    if (angle < 0.0f) {
        negative = angle - 3.1415927f;
        wrapped = (negative - (Trunc(negative / 6.2831855f) * 6.2831855f)) + 3.1415927f;
    } else {
        positive = angle + 3.1415927f;
        wrapped = (positive - (Trunc(positive / 6.2831855f) * 6.2831855f)) - 3.1415927f;
    }
    *heading = wrapped;
    if (func_00343800(owner) == 0) {
        M2C_FIELD(state, f32 *, 0x5C) = RANDOM(-0.5235987f, 0.5235987f);
        M2C_FIELD(state, f32 *, 0x54) = RANDOM_NEXT(-1.0471973f, 1.0471973f);
    } else {
        M2C_FIELD(state, f32 *, 0x5C) = RANDOM(-0.8726645f, 0.8726645f);
        M2C_FIELD(state, f32 *, 0x54) = RANDOM_NEXT(-0.5235987f, 0.5235987f);
    }
    if ((func_0034AB70() == 0) &&
        ((mode = M2C_FIELD(state, s32 *, 0x180), (mode == 2)) ||
         (mode == 3))) {
        factor = 1.5f;
        func_00168968(factor, 5.0f, -5.0f);
        func_00168838(factor, 0.5f);
        func_0020C0F8(-0.4f, 3.0f, 3.0f, 0.0f);
        s32 updated = M2C_FIELD(state, s32 *, 0x180);
        if (updated == 2) {
            func_00168888(1.025f, 1.03f);
            M2C_FIELD(owner, s32 *, 0x828) = updated;
            M2C_FIELD(owner, s32 *, 0x824) = updated;
            M2C_FIELD(owner, s32 *, 0x820) = (s32) (D_00635484 * 0.6f);
        }
    }
    M2C_FIELD(M2C_FIELD(state, void **, 0), void (**)(void *), 0x1C)(state);
    s32 first = D_00712BC8.a;
    s32 second = D_00712BC8.b;
    M2C_FIELD(state, s32 *, 0x140) = first;
    M2C_FIELD(state, s32 *, 0x144) = second;
    func_00351218(state);
}
