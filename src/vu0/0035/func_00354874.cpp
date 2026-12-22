/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* The track layouts are inferred from the interpolation and update calls. */
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    Vec value, start, end;
};

struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

static inline Vec WithY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline f32 GetY(Vec v)
{
    f32 y;
    Words r = __builtin_mips5900_prot3w((Words)v);
    /* matching device: extract the low word after rotating Y into place. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

static inline bool Done(f32 duration, f32 time) { return duration <= time; }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

struct Arc {
    u8 pad[0x50];
    VectorTrack path;
    ScalarTrack height;
};

extern "C" {
Vec func_0047DACC(Vec, f32);
void func_00354874(Arc **handle, s128 offset);
}

/* Moves an arc and its running tracks by an offset. */
void func_00354874(Arc **handle, s128 offset)
{
    Arc *self = *handle;
    if (Done(self->path.duration, self->path.time)) {
        self->path.value = Add(self->path.value, WithY(offset, 0.0f));
        Vec v = func_0047DACC(self->path.value, 0.0f);
        self->path.start = self->path.end = self->path.value = v;
        self->path.time = self->path.duration = 0.0f;
    } else {
        self->path.start = Add(WithY((s128)self->path.start, self->height.start), (Vec)offset);
        self->path.end = Add(WithY((s128)self->path.end, self->height.end), (Vec)offset);
    }
    Arc *now = *handle;
    f32 y = GetY((Vec)offset);
    if (Done(now->height.duration, now->height.time)) {
        now->height.start = now->height.end = now->height.value = now->height.value + y;
        now->height.duration = 0.0f;
        now->height.time = 0.0f;
    } else {
        now->height.start = GetY(WithY((s128)now->path.start, now->height.start)) + y;
        now->height.end = GetY(WithY((s128)now->path.end, now->height.end)) + y;
    }
}
