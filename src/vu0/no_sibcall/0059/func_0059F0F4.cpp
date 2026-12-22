/* matching device: -mvu0-use-vf1-vf31 enables the VU0 subtraction, -fno-optimize-sibling-calls keeps the final call
   before the epilogue. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* Replaces Y, keeping X and the upper pair. */
static inline Vec SetY(Vec v, f32 y)
{
    v4si low;
    /* matching device: insert the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)low);
}

static inline f32 GetY(Vec v)
{
    v4si rotated = __builtin_mips5900_prot3w((v4si)v);
    f32 y;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

/* Layouts and names follow func_0034FD30 and are inferred from the accesses. */
struct Point {
    Vec position;
    u8 pad10[0x2C];
    f32 height;
};
struct Body {
    u8 pad[0x20];
    Point point;
};
struct Settings {
    Vec origin;
    u8 pad10[0x1C];
    f32 f2C;
};
struct Rig {
    /* matching device: a union orders the store of the base height against the clears. */
    union { f32 base; s32 baseBits; };
    f32 f4, f8, height, time, duration;
    s32 flags;
    f32 distance, speed, f24, f28;
};
struct Camera {
    u8 pad[0x204];
    Rig rig;
};
/* An enum lets the state load pass the store of the flags, as in the original. */
enum State { STATE_FIRST, STATE_FOLLOW = 3, STATE_LAST = 0x7FFFFFFF };
struct Action {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0xC];
    Settings settings;
    u8 pad60[0x120];
    State state;
};

extern "C" {
void func_0034FD30(Action *, Camera *);

void func_0059F0F4(Action *self, Camera *camera)
{
    Rig *rig = &camera->rig;
    State state = self->state;
    camera->rig.flags &= ~0x40;
    Settings *settings = &self->settings;
    if (state == STATE_FOLLOW) {
        f32 zero = 0.0f;
        Body *body = self->body;
        Vec offset = Sub(SetY(body->point.position, body->point.height), self->settings.origin);
        camera->rig.f4 = zero;
        camera->rig.f8 = zero;
        f32 height = GetY(offset);
        camera->rig.base = -3.0f;
        camera->rig.duration = 0.05f;
        camera->rig.time = zero;
        camera->rig.height = height - 5.0f;
    } else {
        camera->rig.time = 0.1f;
        camera->rig.duration = 0.1f;
        camera->rig.height = 15.0f;
    }
    rig->f24 = settings->f2C;
    rig->f28 = 0.5f;
    func_0034FD30(self, camera);
}
}
