/* A function of particle.cpp in a file of its own: it does not match next to the others yet. */
#include "game/effects/particle.h"

/* A vector with 0 as w: a direction. */
static inline VecWords asDirection(VecWords v)
{
    VecWords high;
    /* matching device: packs the 0 beside z; t6 stays taken, so that the emitter is read into t5. */
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(0.0f), "r"(v) : "$14");
    return (VecWords)__builtin_mips5900_pcpyld((VecPairs)__builtin_mips5900_prot3w(high), (VecPairs)v);
}

/* The frame of the emitter as plain vectors. */
struct ViewAxes {
    s32 unknown_00;
    const Emitter *element;     /* 0x04 */
    Vec row[4];                 /* 0x10 */
};

static inline u128 movedByEmitter(const ViewAxes *view, u128 bits)
{
    Vec v = (Vec)bits;
    Vec t, r;
    t = __builtin_mips5900_vmulbc(15, view->row[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, view->row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, view->row[2], v, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, view->row[3], v, 8, r);
    return (u128)r;
}

/* How far "Gravity" has pulled a particle away from its straight path at this time: a setting that says the distance itself, not
 * a force. With "RotGravity" it is a direction of the emitter, otherwise one of the world in the size that the emitter had at the
 * birth. */
extern "C" u128 BaseParticle_gravityAt(const BaseParticle *self, const ParticleView *axes, f32 time)
{
    const ViewAxes *view = (const ViewAxes *)axes;
    const VectorCourse *gravity = &self->gravity;
    f32 x = evaluate(&self->gravity.curves->lane[0], time, getX(self->gravity.start.quad),
                     simd_getX(self->gravity.change.quad));
    f32 changeY = simd_getY(gravity->change.quad);
    f32 y = EffectCurve_evaluate(&gravity->curves->lane[1], time, laneY(gravity->start.quad), changeY);
    f32 changeZ = simd_getZ(gravity->change.quad);
    f32 z = EffectCurve_evaluate(&gravity->curves->lane[2], time, laneZ(gravity->start.quad), changeZ);
    f32 changeW = Vector_getW(gravity->change.quad);
    f32 w = EffectCurve_evaluate(&gravity->curves->lane[3], time, laneW(gravity->start.quad), changeW);
    VecWords value[1];
    value[0] = (VecWords)simd_Vector_make(x, y, z, w);

    VecWords way = asDirection(value[0]);
    const Emitter *element = view->element;
    /* matching device: keeps the switch in t5 over the branch. */
    register u32 rotates asm("$13");
    rotates = element->emission.rotateGravity;
    if (rotates)
        way = (VecWords)movedByEmitter(view, (u128)way);
    else
        way = (VecWords)__builtin_mips5900_vmul(15, *(const Vec *)&self->birthFrame.scale, (Vec)way, (Vec)way);
    return (u128)way;
}
