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
    register f32 y asm("t4");
    Words r = __builtin_mips5900_prot3w((Words)v);
    /* matching device: extract the rotated Y word into t4. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

extern "C" {
f32 func_0057F658(f32);
void func_003319A4(VectorTrack *, Words, s32, f32);
Vec func_00331AA8(VectorTrack *);
f32 func_00331948(f32 *);
}

extern "C" const f32 D_00713694, D_00713690;
extern "C" f32 func_003318A0(f32 *, f32);
extern "C" void func_00354F18(Arc *);

extern "C" void func_00354D14(Arc *self)
{
    VectorTrack *path = &self->path;
    ScalarTrack *track = &self->height;
    func_00331AA8(path);
    func_00331948(&track->time);

    /* matching device: use f1 for elapsed time before dividing by the duration. */
    register f32 time asm("$f1") = self->height.time;
    f32 length = self->height.duration;
    f32 t = length == 0.0f ? 1.0f : time / length;
    /* matching device: form the address of 4.0f in t5 after the division. */
    register const f32 *factor asm("t5");
    asm("la %0,%1" : "=r"(factor) : "i"(&D_00713694), "f"(t));
    /* matching device: retain a copy of t in f1 before squaring it. */
    register f32 u asm("$f1") = t;
    asm("" : "+f"(t) : "f"(u));
    /* matching device: subtract the square in f0 to compute t times one minus t. */
    register f32 parabola asm("$f0");
    asm("sub.s %0,%1,%2" : "=f"(parabola) : "f"(u), "f"(t * t));
    /* matching device: compute the height span while the square is live. */
    f32 span;
    asm("sub.s %0,%1,%2" : "=f"(span) : "f"(track->end), "f"(track->start), "f"(t * t));
    f32 scale = parabola * *factor;
    /* matching device: keep the product separate from the unscaled parabola. */
    asm("" : "+f"(scale) : "f"(parabola));
    /* matching device: store height before reloading time for the progress check. */
    *(volatile f32 *)&track->value = track->start + span * scale;

    f32 progress = func_003318A0(&track->time, *(volatile f32 *)&self->height.time);
    /* matching device: form the address of 1.0f in t6 for the completion test. */
    register const f32 *limit asm("t6");
    asm("la %0,%1" : "=r"(limit) : "i"(&D_00713690));
    if (progress >= *limit) {
        Vec raw = self->path.value;
        f32 level = self->height.value;
        Pair high = __builtin_mips5900_pcpyud((Pair)raw, (Pair)raw);
        /* matching device: insert Y from t4 after saving the high pair. */
        register f32 lane asm("t4") = level;
        Pair low;
        asm("pextlw %0,%1,%2" : "=r"(low) : "r"(lane), "r"(raw));
        Vec current = (Vec)__builtin_mips5900_pcpyld(high, low);
        /* matching device: retain a vector copy in vf2 and a packed copy for GetY. */
        register Vec position asm("vf2") = current;
        asm("" : "+j"(position), "+r"(current));
        f32 y = GetY(current);
        f32 duration = self->height.duration * 0.3f;
        /* matching device: set up f12 before comparing the next bounce height. */
        register f32 lengthArg asm("$f12") = duration;
        asm("" : "+f"(lengthArg));
        f32 bounce = (self->height.end - y) * 0.15f;
        if (__builtin_fabsf(bounce) < 0.4f) {
            Vec flat = WithY(self->path.value, 0.0f);
            self->path.value = flat;
            self->path.end = flat;
            self->path.start = flat;
            self->path.time = self->path.duration = 0.0f;
            self->height.start = self->height.end = self->height.value;
            self->height.time = self->height.duration = 0.0f;
            self->done = 1;
        } else {
            Vec delta = __builtin_mips5900_vsub(15, self->path.end, position, position);
            delta = WithY(delta, 0.0f);
            Vec half = __builtin_mips5900_vmulf(15, delta, 0.5f, delta);
            Vec next = __builtin_mips5900_vadd(15, position, half, half);
            self->height.start = self->height.value;
            self->height.end = y + bounce;
            self->height.duration = duration;
            /* matching device: finish the three track stores before reusing the time argument. */
            asm("" : "+f"(lengthArg) : "m"(self->height.start), "m"(self->height.duration), "m"(self->height.end));
            /* matching device: clamp the initial time in f1 without overwriting zero. */
            register f32 initial asm("$f1");
            asm("min.s %0,%1,%2" : "=&f"(initial) : "f"(0.0f), "f"(duration));
            self->height.time = initial;
            self->height.curve = (s32)func_0057F658;
            func_003319A4(path, (Words)next, (s32)func_0057F658, lengthArg);
        }
    }
    self->speed *= 0.95f;
    func_00354F18(self);
}
