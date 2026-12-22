#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts and names are inferred from the accesses. */
struct Pose {
    Vec translation;
    u128 rotation;
    Vec scale;
};

struct PoseKey : Pose {
    f32 time;
    bool step;
};

extern "C" u128 func_003AC4B0(u128, u128, f32);

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

/* The references keep the write of one vector ahead of the reads of the next, as retail has them. */
static inline void blend(Vec &out, Vec &a, Vec &b, f32 weightA, f32 weightB, f32 factor)
{
    out = scale(add(scale(a, weightA), scale(b, weightB)), factor);
}

/* Interpolates two pose keys at `time`: linear for translation and scale, func_003AC4B0 for the rotation. */
extern "C" void func_0025FD94(Pose *out, PoseKey *previous, PoseKey *next, f32 time)
{
    f32 after = next->time - time;
    f32 before = time - previous->time;
    f32 total = before + after;
    blend(out->translation, previous->translation, next->translation, after, before, 1.0f / total);
    blend(out->scale, previous->scale, next->scale, after, before, 1.0f / total);
    /* matching device: read the second rotation before the first. */
    u128 end = next->rotation;
    out->rotation = func_003AC4B0(previous->rotation, end, after / total);
}
