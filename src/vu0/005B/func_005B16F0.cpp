#include "common.h"

/* matching device: enable VU0 registers for vector arithmetic. */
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

struct Hit {
    Vec point;
    u8 pad[0x1C];
    u8 hit;
};

extern "C" void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);

struct Material {
    u8 pad[0x30];
    f32 scale;
};

struct Model {
    u8 pad[0x148];
    Material *material;
};

struct Object {
    u8 pad[8];
    Model *model;
};

/* Positions, direction and timeout are inferred from the segment test and updates. */
struct State {
    u8 pad[0x58];
    s32 field58;
    Object *object;
    u8 pad60[0xC];
    f32 remaining, rate, amount;
    u8 pad78[0x18];
    VectorTrack path;
    ScalarTrack height;
    u8 padE8[8];
    Vec direction;
    s32 field100;
    f32 time;
    s32 field108;
    u8 stopped, fading;
    u8 pad10E[2];
    s32 countdown;
};

extern "C" {
extern f32 D_00635488;
#ifdef VERSION_SCPS_15096
extern f32 D_00697000, D_0069700C;
#else
extern f32 D_00697004;
#endif
void func_0033AAEC(void *);
void func_0020AF68(State *);
Vec func_00331AA8(VectorTrack *);
f32 func_00331948(f32 *);
f32 func_0044C3A8(Vec);
}

extern "C" void func_005B16F0(State *self)
{
    self->time -= D_00635488;
    func_0033AAEC(&self->field58);
    if (self->countdown > 0) {
        if (--self->countdown == 0)
            func_0020AF68(self);
        return;
    }
    if (self->time <= 0.0f) {
        func_0020AF68(self);
        return;
    }
    if (!self->fading && self->time <= 0.2f) {
        self->fading = 1;
        if (self->time > 0.2f)
            self->time = 0.2f;
#ifdef VERSION_SCPS_15096
        self->object->model->material->scale = D_00697000 * 44.0f / D_0069700C;
#else
        self->object->model->material->scale = D_00697004 * 44.0f;
#endif
        self->remaining = self->time;
        self->rate = 4.0f;
        self->amount = 2.0f;
    }
    if (self->stopped)
        return;

    VectorTrack *path = &self->path;
    ScalarTrack *track = &self->height;
    Vec point = WithY(self->path.value, self->height.value);
    Vec dir = self->direction;
    Vec ahead = __builtin_mips5900_vmulf(15, dir, 7.0f, dir);
    Vec behind = __builtin_mips5900_vmulf(15, dir, -15.0f, dir);
    Hit result;
    func_0029023C(&result, __builtin_mips5900_vadd(15, point, behind, point),
                  __builtin_mips5900_vadd(15, point, ahead, point), 0, 0, 0);
    if (result.hit) {
        f32 zeroTime = 0.0f;
        self->stopped = 1;
        self->path.duration = zeroTime;
        /* matching device: move zero to t7 before storing the elapsed time. */
        register f32 zero asm("t7") = zeroTime;
        asm("swc1 %1,%0" : "=m"(self->path.time) : "f"(zeroTime), "r"(zero));
        /* matching device: keep the direction in vf2 for the segment subtraction. */
        register Vec ray asm("vf2") = self->direction;
        Vec delta = __builtin_mips5900_vmulf(15, ray, 7.0f, ray);
        /* matching device: load the hit point after clearing both path times. */
        asm("" : "+j"(delta) : "r"(zero) : "memory");
        Vec stop = __builtin_mips5900_vsub(15, result.point, delta, delta);
        Vec flat = WithY(stop, zero);
        self->path.value = flat;
        self->path.end = flat;
        self->path.start = flat;
        f32 y = func_0044C3A8(stop);
        self->height.value = y;
        self->height.end = y;
        self->height.start = y;
        self->height.time = self->height.duration = zeroTime;
    } else {
        func_00331AA8(path);
        func_00331948(&track->time);
    }
}
