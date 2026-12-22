/* func_001664B8: emitter base constructor. It copies the placement from the launch description, scales the two
   velocity vectors, and picks the random curves of the emitter from its settings. Field names are guesses. */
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

struct Matrix {
    s128 r[4];
};

struct Settings {
    u8 pad[0x150];
    VectorRange scale, color;
    u8 pad210[0x60];
    ScalarRange scalar[4];
    u8 pad2D0[0x18];
    ScalarRange spin;
    u8 pad300[0x18];
    u8 columns, rows, random;
};

struct Data {
    u8 pad[0x50];
    Settings settings;
};

struct Source {
    s32 pad;
    Data *data;
};

struct Launch {
    s32 pad;
    Source *source;
    u8 pad8[8];
    Matrix matrix;
    s128 position, normal, velocity, force;
    f32 life, phase, speed, gravity, sizeY, sizeX;
};

struct Emitter {
    void *table;
    f32 life, sizeX, sizeY, time, gravity, phase;
    s32 frame;
    Matrix matrix;
    s128 position, normal, velocity, force;
    u8 padA0[0x10];
    VectorCurve scale;
    ScalarCurve alpha, width, height, spin;
    VectorCurve color;
};

extern "C" {
extern s32 D_006A5F28;
void func_00441F40(Matrix *);
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw, xy;
    /* matching device: pack the scalar words of each half directly. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline VectorCurve sampleScale(const Settings *const settings)
{
    const VectorRange *range = &settings->scale;
    s128 from = settings->scale.fromMin;
    Vec spread = __builtin_mips5900_vsub(15, (Vec)settings->scale.fromMax, (Vec)from, spread);
    Vec offset = __builtin_mips5900_vmul(15, spread, randomVector(), offset);
    s128 to = settings->scale.toMin;
    Vec toSpread = __builtin_mips5900_vsub(15, (Vec)settings->scale.toMax, (Vec)to, toSpread);
    s128 start = (s128)__builtin_mips5900_vadd(15, (Vec)from, offset, offset);
    Vec toOffset = __builtin_mips5900_vmul(15, toSpread, randomVector(), toOffset);
    s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)to, toOffset, toOffset);
    s32 x = settings->scale.lane[0].absolute != 0;
    s32 y = settings->scale.lane[1].absolute != 0;
    s32 z = settings->scale.lane[2].absolute != 0;
    s32 w = settings->scale.lane[3].absolute != 0;
    u128 one = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    Vec flags = (Vec)func_0044BD3C(x, y, z, w);
    Vec mask = __builtin_mips5900_vsub(15, (Vec)one, flags, mask);
    Vec kept = __builtin_mips5900_vmul(15, (Vec)start, mask, kept);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)end, kept, delta);
    return func_0049E710(start, (s128)delta, range);
}

static inline VectorCurve sampleColor(const Settings *const settings)
{
    const VectorRange *range = &settings->color;
    s128 from = settings->color.fromMin;
    Vec spread = __builtin_mips5900_vsub(15, (Vec)settings->color.fromMax, (Vec)from, spread);
    Vec offset = __builtin_mips5900_vmul(15, spread, randomVector(), offset);
    s128 to = settings->color.toMin;
    Vec toSpread = __builtin_mips5900_vsub(15, (Vec)settings->color.toMax, (Vec)to, toSpread);
    s128 start = (s128)__builtin_mips5900_vadd(15, (Vec)from, offset, offset);
    Vec toOffset = __builtin_mips5900_vmul(15, toSpread, randomVector(), toOffset);
    s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)to, toOffset, toOffset);
    s128 one = func_0044BD3C(1.0f, 1.0f, 1.0f, 1.0f);
    s32 x = settings->color.lane[0].absolute != 0;
    s32 y = settings->color.lane[1].absolute != 0;
    s32 z = settings->color.lane[2].absolute != 0;
    s32 w = settings->color.lane[3].absolute != 0;
    Vec flags = (Vec)func_0044BD3C(x, y, z, w);
    Vec mask = __builtin_mips5900_vsub(15, (Vec)one, flags, mask);
    Vec kept = __builtin_mips5900_vmul(15, (Vec)start, mask, kept);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)end, kept, delta);
    return func_0049E710(start, (s128)delta, range);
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

extern "C" void func_001664B8(Emitter *self, Launch *launch)
{
    self->table = &D_006A5F28;
    func_00441F40(&self->matrix);
    self->sizeX = launch->sizeX;
    self->sizeY = launch->sizeY;
    self->time = 0.0f;
    self->life = launch->life;
    self->matrix = launch->matrix;
    self->position = launch->position;
    self->normal = launch->normal;
    Vec velocity = (Vec)launch->velocity;
    self->velocity = (s128)__builtin_mips5900_vmulf(15, velocity, launch->speed, velocity);
    Vec force = (Vec)launch->force;
    self->force = (s128)__builtin_mips5900_vmulf(15, force, launch->speed, force);

    const Data *data = launch->source->data;
    const Settings *settings = &data->settings;
    SAMPLE_SCALAR(&self->alpha, data->settings.scalar[1]);
    SAMPLE_SCALAR(&self->width, settings->scalar[2]);
    self->gravity = launch->gravity;
    SAMPLE_SCALAR(&self->spin, settings->spin);
    self->scale = sampleScale(settings);
    self->color = sampleColor(settings);
    SAMPLE_SCALAR(&self->height, settings->scalar[0]);
    self->phase = launch->phase;
    if (settings->random) {
        s32 frames = settings->columns * settings->rows;
        self->frame = (s32)(randomUnit() * frames);
    } else {
        self->frame = 0;
    }
}

} // namespace EmitterCurves
