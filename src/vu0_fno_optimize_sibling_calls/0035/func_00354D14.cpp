#include "common.h"

/* matching device: enable VU0 registers and keep the final call before the epilogue. */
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

struct Arc {
    u8 pad[0x50];
    VectorTrack path;
    ScalarTrack height;
    u8 padA8[0x28];
    f32 speed;
    u8 padD4[8];
    u8 done;
};

extern "C" {
f32 func_0057F658(f32);
void func_003319A4(VectorTrack *, Words, s32, f32);
Vec func_00331AA8(VectorTrack *);
f32 func_00331948(f32 *);
f32 func_003318A0(f32 *, f32);
void func_00354F18(Arc *);
}

static inline s128 withY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec withY(Vec v, f32 y) { return (Vec)withY((s128)v, y); }

static inline f32 getY(s128 v)
{
    f32 y;
    Words r = __builtin_mips5900_prot3w((Words)v);
    /* matching device: transfer the low word into a scalar register. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 k) { return __builtin_mips5900_vmulf(15, a, k, a); }

static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: abs.s without the FPU latency of the builtin. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

static inline f32 least(f32 a, f32 b)
{
    f32 r;
    /* matching device: min.s helper, as in func_00331948. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 ratio(f32 time, f32 duration) { return duration == 0.0f ? 1.0f : time / duration; }
static inline void blend(f32 &out, f32 from, f32 to, f32 t) { out = from + (to - from) * t; }

/* Moves along the path while the height follows a parabola. At the end of an arc the next, lower bounce starts, or
 * the object comes to rest when the bounce would be too small. */
extern "C" void func_00354D14(Arc *self)
{
    VectorTrack *path = &self->path;
    ScalarTrack *track = &self->height;
    func_00331AA8(path);
    func_00331948(&track->time);

    /* matching device: two working values, used for the progress and its length here and for the next bounce below. */
    f32 t = self->height.time;
    f32 s = self->height.duration;
    t = ratio(t, s);
    t = 4.0f * (t - t * t);
    blend(track->value, track->start, track->end, t);

    if (func_003318A0(&track->time, self->height.time) >= 1.0f) {
        s128 position = withY((s128)self->path.value, self->height.value);
        f32 y = getY(position);
        s = self->height.duration;
        f32 duration = s * 0.3f;
        f32 bounce = (self->height.end - y) * 0.15f;
        if (absolute(bounce) < 0.4f) {
            Vec flat = withY(self->path.value, 0.0f);
            self->path.value = flat;
            self->path.end = flat;
            self->path.start = flat;
            self->path.time = self->path.duration = 0.0f;
            self->height.start = self->height.end = self->height.value;
            self->height.time = self->height.duration = 0.0f;
            self->done = 1;
        } else {
            Vec delta = withY(sub(self->path.end, (Vec)position), 0.0f);
            Vec next = add((Vec)position, scale(delta, 0.5f));
            s = y + bounce;
            t = least(0.0f, duration);
            self->height.start = self->height.value;
            self->height.end = s;
            self->height.time = t;
            self->height.duration = duration;
            self->height.curve = (s32)func_0057F658;
            func_003319A4(path, (Words)next, (s32)func_0057F658, duration);
        }
    }
    self->speed *= 0.95f;
    func_00354F18(self);
}
