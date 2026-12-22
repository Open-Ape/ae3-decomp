#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));
struct Name { s128 lo, hi; };

/* Positions and heights have separate interpolation records. */
struct Height {
    f32 time, length;
    void *curve;
    f32 value, from, to;
};
struct Motion {
    f32 time, length;
    void *curve;
    Words value, from, to;
    Height height;
};
struct Actor {
    u8 pad[8];
    void *handle;
    u8 padC[0x70 - 0xC];
    Name ownerKey, pointKey;
    u8 padB0[8];
    s32 state;
    Words start, point;
};

extern "C" {
s32 func_003334E4(Actor *, Words, Words);
void *func_00271710();
void func_003714F4(void *, const Name &, const Name &);
void func_0033C2B4(Actor *);
Motion *func_00354868(void *);
const Name &func_00207F78();
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32);
void func_00354AEC(void *, Words, Words, f32, f32, f32);
Words func_003319C8(Motion *, f32);
f32 func_003318E0(Height *, f32);
void func_00354A18(void *, f32);
extern const char D_0070E040[];
void func_0035AB88(Name *, const char *);
void *func_00165518(s128 *, Name *, Words, Words);
}

static inline Words SetY(Words v, f32 y)
{
    Words xy;
    /* matching device: replace the Y lane without spilling the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Words)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

static inline f32 GetY(Words v)
{
    f32 y;
    /* matching device: read the rotated low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w(v)));
    return y;
}

static inline Words PackPair(f32 x, f32 y)
{
    Words p;
    /* matching device: assemble two scalar lanes in a packed register. */
    asm("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
typedef float VuFloats __attribute__((vector_size(16)));
static inline f32 Random(f32 low, f32 high)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one asm("vf0");
    register VuFloats r asm("vf1");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
#endif

extern "C" bool func_00333260(Actor *self, Words start, Words end, bool instant, bool force)
{
    Name value;
    s128 handle;
    s32 failed = 0;
    if (!func_003334E4(self, start, end)) {
        if (force) {
            /* matching device: keep the forced path separate until the byte test. */
            asm("" : "+r"(failed));
        } else {
            failed = 1;
        }
    }
    if ((u8)failed) {
        const Name &key = self->ownerKey;
        /* matching device: stage the table in a0 between the two clears. */
        register void *table asm("a0") = func_00271710();
        value.lo = 0;
        value.hi = 0;
        func_003714F4(table, key, value);
        table = func_00271710();
        value.lo = 0;
        value.hi = 0;
        func_003714F4(table, self->pointKey, value);
        return false;
    }
    self->state = 0;
    func_0033C2B4(self);
    if (instant) {
        void *motionHandle = self->handle;
        self->start = start;
        self->point = start;
        Motion *m = func_00354868(motionHandle);
        Words point = self->point;
        /* matching device: share f1 between the time and height resets. */
        register f32 zero asm("$f1") = 0.0f;
        Words flat = SetY(point, zero);
        f32 y = GetY(point);
        m->from = flat;
        m->value = flat;
        m->length = zero;
        m->time = zero;
        /* matching device: defer the final position store until the height is ready. */
        asm("" : "+r"(flat));
        m->height.value = y;
        m->height.to = y;
        m->height.from = y;
        m->to = flat;
        m->height.length = zero;
        m->height.time = zero;
    } else {
#ifdef VERSION_SCPS_15096
        f32 factor = Random(0.9f, 1.1f);
#else
        f32 factor = func_0036F548(D_00698E48, 0.9f, 1.1f);
#endif
        f32 time = factor * 1.4f;
        func_00354AEC(self->handle, self->start, self->point, time, factor * 30.0f, -200.0f);
        Motion *m = func_00354868(self->handle);
        Words pos = func_003319C8(m, time);
        f32 y = func_003318E0(&m->height, time);
        /* matching device: transfer the height to a general register before packing. */
        asm("" : "+r"(y));
        self->point = SetY(pos, y);
#ifdef VERSION_SCPS_15096
        func_00354A18(self->handle, Random(1.0f, 1.3f));
#else
        func_00354A18(self->handle, func_0036F548(D_00698E48, 1.0f, 1.3f));
#endif
        func_0035AB88(&value, D_0070E040);
        Words scale = __builtin_mips5900_ppacw(PackPair(0.8f, 0.0f), PackPair(0.8f, 0.8f));
        func_00165518(&handle, &value, self->start, scale);
    }
    const Name &key = self->ownerKey;
    /* matching device: retain the table in s0 across the owner lookup. */
    register void *table asm("s0") = func_00271710();
    /* matching device: bind the register before the nested call. */
    asm("" : "+r"(table));
    func_003714F4(table, key, func_00207F78());
    table = func_00271710();
    value.lo = (s128)self->point;
    value.hi = 0;
    func_003714F4(table, self->pointKey, value);
    return true;
}
