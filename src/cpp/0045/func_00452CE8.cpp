#include "common.h"

extern "C" u128 func_0044BD80(u128, s32, f32);

struct Vec4;

/* One lane of a vector: the vector's address and the lane number. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) const { p->q = func_0044BD80(p->q, i, f); }

/* matching device: min.s and max.s as one-instruction helpers, so the lane arithmetic is scheduled first. */
static inline f32 Larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

enum Follow { FOLLOW_SEPARATE, FOLLOW_X, FOLLOW_Z, FOLLOW_ALL };

struct RailCamera;
struct RailMethods {
    u8 pad[0x1C];
    Vec4 (*position)(RailCamera *);
};
struct RailCamera {
    RailMethods *vt;
    u8 pad4[0x2C];
    Vec4 eye, target;
    u8 pad50[0x50];
    Vec4 eyeFrom, eyeTo, targetFrom, targetTo, low, high;
    Follow follow;
};

extern "C" {
extern u8 D_00635548;

/* Moves the camera between two poses by the player's place inside a box. */
void func_00452CE8(RailCamera *self)
{
    if (D_00635548)
        return;
    f32 rate[3];
    Vec4 player = self->vt->position(self);
    for (s32 i = 0; i < 3; i++) {
        f32 range = self->high[i] - self->low[i];
        if (range != 0.0f)
            rate[i] = (player[i] - self->low[i]) / range;
        else
            rate[i] = 0.0f;
    }
    switch (self->follow) {
    case FOLLOW_X:
        rate[1] = rate[0];
        break;
    case FOLLOW_Z:
        rate[1] = rate[2];
        break;
    case FOLLOW_ALL:
        break;
    }
    Vec4 eye, target;
    for (s32 i = 0; i < 3; i++) {
        rate[i] = Smaller(Larger(rate[i], 0.0f), 1.0f);
        eye[i] = (self->eyeTo[i] - self->eyeFrom[i]) * rate[i] + self->eyeFrom[i];
        target[i] = (self->targetTo[i] - self->targetFrom[i]) * rate[i] + self->targetFrom[i];
    }
    self->eye = eye;
    self->target = target;
}
}
