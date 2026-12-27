/*
 * Where an emitter stands in its effect, how it is turned and how large it is: the three settings "Pos", "Rot" and "Scale" of
 * its description (TransformSettings), and what is made of them for each emitter that starts (ElementTransform).
 * ElementTransform_update, which calculates the placement in each field, stands in the folder transform_editor.
 */
#include "game/effects/emitter.h"
#include "effect_random.h"

/* Called for the settings of each emitter. Positions go from -100 to 100, angles from -10 to 10 full turns, sizes from 0 to 100;
 * w is always between 0 and 1. */
extern "C" void TransformSettings_register(TransformSettings *self, ParameterSet *parameters)
{
    ParameterSet_add(parameters, new TimeVectorParameter(EffectName("Pos"), &self->position, -100.0f, 100.0f, 0.01f, 0.0f)),
    ParameterSet_add(parameters, new TimeVectorParameter(EffectName("Rot"), &self->angle, -10.0f, 10.0f, 0.001f, 0.0f)),
    ParameterSet_add(parameters, new TimeVectorParameter(EffectName("Scale"), &self->scale, 0.0f, 100.0f, 0.1f, 1.0f));
}

/* Draws a course: the start between min and max, the end between dmin and dmax. Lanes with the switch "offset" take the drawn end
 * as the change, the others go to it. */
/* matching device: one constant index into the three settings, so that each value is addressed from the first of them; and the
 * vector of ones made by a call or in place. */
struct ThreeSettings {
    TimeVector all[3];      /* the same as TransformSettings: position, angle, scale */
};
template <bool onesInPlace>
static inline __attribute__((always_inline)) VectorCourse drawCourse(const ThreeSettings *const settings, const s32 i)
{
    Vec spread, moved, endSpread, endMoved, ends, kept, change;
    const EffectCurves *curves = &settings->all[i].curves;
    u128 start = *(const u128 *)&settings->all[i].limits[0];
    spread = __builtin_mips5900_vsub(15, *(const Vec *)&settings->all[i].limits[4], (Vec)start, spread);
    moved = __builtin_mips5900_vmul(15, spread, randomVector(), moved);
    u128 end = *(const u128 *)&settings->all[i].limits[8];
    endSpread = __builtin_mips5900_vsub(15, *(const Vec *)&settings->all[i].limits[12], (Vec)end, endSpread);
    u128 from = (u128)__builtin_mips5900_vadd(15, (Vec)start, moved, moved);
    endMoved = __builtin_mips5900_vmul(15, endSpread, randomVector(), endMoved);
    u128 to = (u128)__builtin_mips5900_vadd(15, (Vec)end, endMoved, endMoved);
    u128 ones;
    if (!onesInPlace)
        ones = simd_Vector_make(1.0f, 1.0f, 1.0f, 1.0f);
    s32 x = settings->all[i].curves.lane[0].offset.on != 0;
    s32 y = settings->all[i].curves.lane[1].offset.on != 0;
    s32 z = settings->all[i].curves.lane[2].offset.on != 0;
    s32 w = settings->all[i].curves.lane[3].offset.on != 0;
    if (onesInPlace)
        ones = makeVecHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    Vec offsets = (Vec)simd_Vector_make(x, y, z, w);
    ends = __builtin_mips5900_vsub(15, (Vec)ones, offsets, ends);
    kept = __builtin_mips5900_vmul(15, (Vec)from, ends, kept);
    change = __builtin_mips5900_vsub(15, (Vec)to, kept, change);
    return VectorCourse(from, asBits(change), curves);
}

/* The same as ElementTransform_construct, for a class below this one; nothing calls it. */
extern "C" void ElementTransform_construct_base(ElementTransform *self, const TransformSettings *settings)
{
    Matrix_construct(&self->placement.matrix);
    self->position = drawCourse<true>((const ThreeSettings *)settings, 0);
    self->angle = drawCourse<false>((const ThreeSettings *)settings, 1);
    self->scale = drawCourse<false>((const ThreeSettings *)settings, 2);
}

/* Called when an emitter starts. The placement is not set before the first ElementTransform_update. */
extern "C" void ElementTransform_construct(ElementTransform *self, const TransformSettings *settings)
{
    Matrix_construct(&self->placement.matrix);
    self->position = drawCourse<false>((const ThreeSettings *)settings, 0);
    self->angle = drawCourse<false>((const ThreeSettings *)settings, 1);
    self->scale = drawCourse<false>((const ThreeSettings *)settings, 2);
}
