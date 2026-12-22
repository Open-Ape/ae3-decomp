#include "common.h"

/* matching device: -fno-exceptions lets the stack adjustment fill the branch delay slot. */
typedef long long v2di __attribute__((vector_size(16)));
struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const row;
    const s32 index;
    Lane(Vec4 *r, s32 i) : row(r), index(i) {}
    void operator=(f32 f) const;
    operator f32() const;
};

struct Vec4 {
    v2di q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    v2di t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(row->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Lane i of v replaced by f, the inline form of func_0044BD80. */
static inline v2di insert(v2di v, s32 i, f32 f)
{
    i *= 4;
    s32 shift = 16 - i;
    v2di mask = (v2di)(s128)0xFFFFFFFFu;
    v2di word;
    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(f), "r"(mask));
    /* matching device: rotate the word and the mask into the lane, with the mask as the first operand. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %1,%1,%1\n\tqfsrv %0,%0,%0" : "+r"(mask), "+r"(word) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(s128)0);
    return __builtin_mips5900_por(__builtin_mips5900_pand(v, mask), word);
}

inline void Lane::operator=(f32 f) const { row->q = insert(row->q, index, f); }

/* matching device: single-instruction larger and smaller of two floats. */
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Layout inferred from the component loop; the same state as func_00389D9C. */
struct State {
    u8 pad[0x80];
    Vec4 value, low, high, period;
    u8 gap[0x22], clamp, wrap;
};

/* Keeps each component of the value between its limits. */
extern "C" void func_00389BEC(State *p)
{
    if (p->clamp) {
        for (u32 i = 0; i < 4; ++i)
            p->value[i] = smaller(larger(p->value[i], p->low[i]), p->high[i]);
    }
}
