#include "common.h"

/* matching device: enable VU0 registers and keep the final timer call in this frame. */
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

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

struct Arc {
    u8 pad[0x50];
    VectorTrack path;
    ScalarTrack height;
    u8 padA8[0x28];
    f32 speed;
    u8 padD4[8];
    u8 done;
};

static inline f32 GetY(Vec v)
{
    f32 y;
    Words r = __builtin_mips5900_prot3w((Words)v);
    /* matching device: extract the low word after rotating Y into place. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

extern "C" {
f32 func_0057F658(f32);
f32 func_0057F63C(f32);
void func_003319A4(VectorTrack *, Words, s32, f32);
Vec func_00331AA8(VectorTrack *);
f32 func_00331948(f32 *);
}

struct Hit {
    Vec point;
    u8 pad[0x1C];
    u8 hit;
};

extern "C" void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);

static inline Vec Offset(Vec v, f32 y)
{
    Words xy;
    u128 zw;
    /* matching device: form two lane pairs for the vertical displacement. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(0.0f));
    asm("ppacw %0,%1,%1" : "=r"(zw) : "r"(0.0f));
    Vec delta = (Vec)__builtin_mips5900_ppacw((Words)zw, xy);
    return __builtin_mips5900_vadd(15, v, delta, v);
}

extern "C" void func_00354AEC(Arc **handle, Vec start, Vec end, f32 duration, f32 height, f32 probe)
{
    Hit result;
    /* matching device: set the result pointer in a0 before testing the probe. */
    register Hit *out asm("a0") = &result;
    /* matching device: transfer the endpoint to vf2 while retaining the original vector. */
    register Vec target asm("vf2") = end;
    asm("" : "+j"(target) : "r"(end), "r"(out));
    if (probe != 0.0f) {
        func_0029023C(out, Offset(target, height), Offset(target, probe), 0, 0, 0);
        if (result.hit)
            end = Offset(result.point, 1.0f);
    }

    Arc *self = *handle;
    VectorTrack *path = &self->path;
    ScalarTrack *track = &self->height;
    f32 from = GetY(start);
    f32 to = GetY(end);
    if (from + height < to + height)
        height = to + height - from;

    f32 top = from + height;
    /* matching device: pass the endpoint from s2 to a1 after the height comparison. */
    register Vec dest asm("s2") = end;
    register Words arg asm("a1");
    asm("por %0,$0,%1" : "=r"(arg) : "r"(dest), "f"(to), "f"(height));
    self->height.duration = 0.0f;
    self->height.start = self->height.value = to;
    self->height.end = top;
    f32 zero = self->height.duration;
    self->height.duration = duration;
    Vec flat = WithY(start, zero);
    self->path.value = flat;
    self->path.end = flat;
    self->path.start = flat;
    self->path.duration = zero;
    self->path.time = zero;
    self->height.curve = (s32)func_0057F658;
    f32 t = (__builtin_sqrtf(16.0f - ((from - to) / (top - to)) * 16.0f) + -4.0f) * -0.125f;
    self->height.time = t * duration;
    func_003319A4(path, arg, (s32)func_0057F63C, duration * (1.0f - t));
    func_00331AA8(path);
    func_00331948(&track->time);
}
