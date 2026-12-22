/* func_0016E07C: picks three random vector curves from their ranges and resets the matrix behind them; the unit vector
   of the first curve is packed inline. Field names are
   guesses. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is a file-scope register, so every call counts as a new value of it for the scheduler. */
register Vec unit asm("vf0");

namespace EmitterCurves {

struct VectorCurve {
    s128 q[3];
};

/* Limits of a random vector curve. A lane is either absolute or relative to the start value. */
struct VectorRange {
    struct {
        u8 pad[6];
        u8 absolute;
        u8 tail;
    } lane[4];
    s128 fromMin, fromMax, toMin, toMax;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: the definition takes the result address and the range address as plain words. */
VectorCurve func_0049E710(s128 from, s128 delta, const VectorRange *range);
}

/* The Japanese version has no generator of its own for the effects: it draws from the shared one. */
#ifdef VERSION_SCPS_15096
extern "C" Vec func_00359DE4();
static inline Vec randomVector() { return func_00359DE4(); }
#else
extern "C" Vec func_00168DF0();
static inline Vec randomVector() { return func_00168DF0(); }
#endif

struct Matrix {
    s128 r[4];
};

struct RangeSet {
    VectorRange range[3];
};

struct CurveSet {
    VectorCurve curve[3];
    Matrix matrix;
};

extern "C" void func_00441F40(Matrix *);

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw, xy;
    /* matching device: pack the scalar words of each half directly. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* matching device: the constant index lets every field be addressed from the set. */
static inline VectorCurve samplePacked(const RangeSet *const set, const s32 i)
{
    const VectorRange *range = &set->range[i];
    s128 from = set->range[i].fromMin;
    Vec spread = __builtin_mips5900_vsub(15, (Vec)set->range[i].fromMax, (Vec)from, spread);
    Vec offset = __builtin_mips5900_vmul(15, spread, randomVector(), offset);
    s128 to = set->range[i].toMin;
    Vec toSpread = __builtin_mips5900_vsub(15, (Vec)set->range[i].toMax, (Vec)to, toSpread);
    s128 start = (s128)__builtin_mips5900_vadd(15, (Vec)from, offset, offset);
    Vec toOffset = __builtin_mips5900_vmul(15, toSpread, randomVector(), toOffset);
    s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)to, toOffset, toOffset);
    s32 x = set->range[i].lane[0].absolute != 0;
    s32 y = set->range[i].lane[1].absolute != 0;
    s32 z = set->range[i].lane[2].absolute != 0;
    s32 w = set->range[i].lane[3].absolute != 0;
    u128 one = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    Vec flags = (Vec)func_0044BD3C(x, y, z, w);
    Vec mask = __builtin_mips5900_vsub(15, (Vec)one, flags, mask);
    Vec kept = __builtin_mips5900_vmul(15, (Vec)start, mask, kept);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)end, kept, delta);
    return func_0049E710(start, (s128)delta, range);
}

/* matching device: the constant index lets every field be addressed from the set. */
static inline VectorCurve sample(const RangeSet *const set, const s32 i)
{
    const VectorRange *range = &set->range[i];
    s128 from = set->range[i].fromMin;
    Vec spread = __builtin_mips5900_vsub(15, (Vec)set->range[i].fromMax, (Vec)from, spread);
    Vec offset = __builtin_mips5900_vmul(15, spread, randomVector(), offset);
    s128 to = set->range[i].toMin;
    Vec toSpread = __builtin_mips5900_vsub(15, (Vec)set->range[i].toMax, (Vec)to, toSpread);
    s128 start = (s128)__builtin_mips5900_vadd(15, (Vec)from, offset, offset);
    Vec toOffset = __builtin_mips5900_vmul(15, toSpread, randomVector(), toOffset);
    s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)to, toOffset, toOffset);
    s128 one = func_0044BD3C(1.0f, 1.0f, 1.0f, 1.0f);
    s32 x = set->range[i].lane[0].absolute != 0;
    s32 y = set->range[i].lane[1].absolute != 0;
    s32 z = set->range[i].lane[2].absolute != 0;
    s32 w = set->range[i].lane[3].absolute != 0;
    Vec flags = (Vec)func_0044BD3C(x, y, z, w);
    Vec mask = __builtin_mips5900_vsub(15, (Vec)one, flags, mask);
    Vec kept = __builtin_mips5900_vmul(15, (Vec)start, mask, kept);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)end, kept, delta);
    return func_0049E710(start, (s128)delta, range);
}

extern "C" void func_0016E07C(CurveSet *self, const RangeSet *set)
{
    func_00441F40(&self->matrix);
    self->curve[0] = samplePacked(set, 0);
    self->curve[1] = sample(set, 1);
    self->curve[2] = sample(set, 2);
}

} // namespace EmitterCurves
