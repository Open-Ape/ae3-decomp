#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Hit { s128 point, normal; u8 pad20[0xC]; bool hit; };
/* Inferred from the neighbouring camera update. */
struct Camera {
    u8 pad0[0x90];
    Vec direction;
    s128 position, target;
    u8 padC0[0x14];
    f32 halfAngle;
    u8 padD8[0x10];
    s32 flags;
};
struct Focus { s128 position; bool active; };

extern "C" {
extern Focus D_00693E50;
f32 Vector_dot(Vec, Vec);
f32 fastCos(f32);
void LineHit_constructAnyRadius(Hit *, s128, s128, s32, s32, s32, f32);
void mgsStage_raiseAlert(s32);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline bool inCone(Camera *self, Vec direction)
{
    f32 cosine = Vector_dot(self->direction, direction);
    return fastCos(self->halfAngle * 0.0174532905f) < cosine;
}

/* Checks whether a security camera sees the player within 100 units, inside its view angle and without a wall between,
 * and raises the alarm if so. */
extern "C" void MGSMonicaCamera_lookForPlayer(Camera *self, s128 target)
{
    self->flags &= ~1;
    Vec point = add((Vec)target, scale(UnitY(), 2.0f));
    s128 position = self->position;
    s128 end = (s128)point;
    Vec delta = sub((Vec)position, point);
    if (Vector_dot(delta, delta) < 10000.0f) {
        if (inCone(self, normalized(sub(point, (Vec)position)))) {
            Hit hit;
            LineHit_constructAnyRadius(&hit, position, end, 0, 0, 0, 0.1f);
            if (!hit.hit) {
                self->target = end;
                self->flags |= 1;
            }
        }
    }
    if ((bool)(self->flags & 1)) {
        Focus *focus = &D_00693E50;
        mgsStage_raiseAlert(2);
        focus->position = self->target;
        focus->active = true;
    }
}
