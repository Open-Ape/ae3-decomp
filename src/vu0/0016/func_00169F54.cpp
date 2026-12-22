/* func_00169F54: constructs an emitter from its settings. After the base constructor it picks one random vector curve and
   three random scalar curves; the constant unit vector is packed inline. Field names are guesses. */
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

struct ScalarRange {
    u8 pad[6];
    u8 absolute;
    f32 fromMin, fromMax, toMin, toMax;
};

struct ScalarCurve {
    f32 from, delta;
    const ScalarRange *range;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: the definition takes the result address and the range address as plain words. */
VectorCurve func_0049E710(s128 from, s128 delta, const VectorRange *range);
}

/* The Japanese version has no generators of its own for the effects: it draws from the shared ones. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern u8 D_00698E48[];
f32 func_0036F4D4(void *);
Vec func_00359DE4();
}
static inline f32 randomUnit() { return func_0036F4D4(D_00698E48); }
static inline Vec randomVector() { return func_00359DE4(); }
#else
extern "C" {
f32 func_00168DAC();
Vec func_00168DF0();
}
static inline f32 randomUnit() { return func_00168DAC(); }
static inline Vec randomVector() { return func_00168DF0(); }
#endif

struct Settings {
    u8 pad[0x10];
    VectorRange vector;
    ScalarRange scalar[3];
};

struct Data {
    u8 pad[0x380];
    Settings settings;
};

struct Emitter {
    void *table;
    u8 pad[0x13C];
    VectorCurve vector;
    ScalarCurve scalar[3];
};

extern "C" {
extern s32 D_006A6048;
/* matching device: the definition names the second argument by its own launch structure. */
void func_001664B8(Emitter *, Data **);
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw, xy;
    /* matching device: pack the scalar words of each half directly. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline VectorCurve sampleVector(const Data *data)
{
    const VectorRange *range = &data->settings.vector;
    s128 from = data->settings.vector.fromMin;
    Vec spread = __builtin_mips5900_vsub(15, (Vec)data->settings.vector.fromMax, (Vec)from, spread);
    spread = __builtin_mips5900_vmul(15, spread, randomVector(), spread);
    s128 to = data->settings.vector.toMin;
    Vec toSpread = __builtin_mips5900_vsub(15, (Vec)data->settings.vector.toMax, (Vec)to, toSpread);
    from = (s128)__builtin_mips5900_vadd(15, (Vec)from, spread, spread);
    toSpread = __builtin_mips5900_vmul(15, toSpread, randomVector(), toSpread);
    to = (s128)__builtin_mips5900_vadd(15, (Vec)to, toSpread, toSpread);
    s32 x = data->settings.vector.lane[0].absolute != 0;
    s32 y = data->settings.vector.lane[1].absolute != 0;
    s32 z = data->settings.vector.lane[2].absolute != 0;
    s32 w = data->settings.vector.lane[3].absolute != 0;
    u128 one = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    Vec flags = (Vec)func_0044BD3C(x, y, z, w);
    Vec mask = __builtin_mips5900_vsub(15, (Vec)one, flags, mask);
    Vec kept = __builtin_mips5900_vmul(15, (Vec)from, mask, kept);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)to, kept, delta);
    return func_0049E710(from, (s128)delta, range);
}

/* matching device: a macro, so that every field is addressed from the object that holds the range. */
#define SAMPLE_SCALAR(out, source)                                                                                   \
    {                                                                                                                \
        ScalarCurve *target = (out);                                                                                 \
        const ScalarRange *range = &(source);                                                                        \
        f32 from = (source).fromMin + ((source).fromMax - (source).fromMin) * randomUnit();                          \
        f32 to = (source).toMin + ((source).toMax - (source).toMin) * randomUnit();                                  \
        f32 delta;                                                                                                   \
        if ((source).absolute)                                                                                       \
            delta = to;                                                                                              \
        else                                                                                                         \
            delta = to - from;                                                                                       \
        ScalarCurve curve;                                                                                           \
        curve.from = from;                                                                                           \
        curve.delta = delta;                                                                                         \
        curve.range = range;                                                                                         \
        *target = curve;                                                                                             \
    }

extern "C" void func_00169F54(Emitter *self, Data **owner)
{
    func_001664B8(self, owner);
    self->table = &D_006A6048;
    const Data *data = *owner;
    const Settings *settings = &data->settings;
    self->vector = sampleVector(data);
    /* The first range is addressed from the data block, the other two from the settings. */
    SAMPLE_SCALAR(&self->scalar[0], data->settings.scalar[0]);
    SAMPLE_SCALAR(&self->scalar[1], settings->scalar[1]);
    SAMPLE_SCALAR(&self->scalar[2], settings->scalar[2]);
}

} // namespace EmitterCurves
