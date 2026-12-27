/* The second copy of the constructor of BaseParticle (particle.cpp), for a particle that is nothing but a BaseParticle. There
 * is no such particle, so nothing calls it. The compiler has made it a little different: it calls simd_Vector_make once more. */
#include "game/effects/particle.h"

extern "C" const void *BaseParticle_vtable[];

/* Draws the start and the end of a vector or a color, each number by itself, and makes a course of it. As pickSecondColor in
 * particle.h, for the settings that all emitters have. The original has two versions of it, which make the vector (1, 1, 1, 1) in
 * place or by a call. */
template <TimeVector EmitterSettings::*setting, bool onesInPlace>
static inline ParticleColor pickVector(const EmitterSettings *const settings) __attribute__((always_inline));
template <TimeVector EmitterSettings::*setting, bool onesInPlace>
static inline ParticleColor pickVector(const EmitterSettings *const settings)
{
#define LIMIT(row) ((const s128 *)(settings->*setting).limits)[row]
#define IS_OFFSET(number) (settings->*setting).curves.lane[number].offset.on != 0
    const EffectCurve *curves = (settings->*setting).curves.lane;
    Vec range, part, endRange, endPart, others, subtracted, change;
    s128 startMin = LIMIT(0);
    range = __builtin_mips5900_vsub(15, (Vec)LIMIT(1), (Vec)startMin, range);
    part = __builtin_mips5900_vmul(15, range, randomVector(), part);
    s128 endMin = LIMIT(2);
    endRange = __builtin_mips5900_vsub(15, (Vec)LIMIT(3), (Vec)endMin, endRange);
    s128 start = (s128)__builtin_mips5900_vadd(15, (Vec)startMin, part, part);
    endPart = __builtin_mips5900_vmul(15, endRange, randomVector(), endPart);
    s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)endMin, endPart, endPart);

    s128 ones;
    if (!onesInPlace)
        ones = (s128)simd_Vector_make(1.0f, 1.0f, 1.0f, 1.0f);
    /* 1 in each lane whose end is an offset to the start. */
    s32 x = IS_OFFSET(0);
    s32 y = IS_OFFSET(1);
    s32 z = IS_OFFSET(2);
    s32 w = IS_OFFSET(3);
    if (onesInPlace)
        ones = (s128)makeVecHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    Vec offsets = (Vec)simd_Vector_make(x, y, z, w);

    /* The start is subtracted from the end in the other lanes. */
    others = __builtin_mips5900_vsub(15, (Vec)ones, offsets, others);
    subtracted = __builtin_mips5900_vmul(15, (Vec)start, others, subtracted);
    change = __builtin_mips5900_vsub(15, (Vec)end, subtracted, change);
    return VectorCourse_construct(start, (s128)change, curves);
#undef LIMIT
#undef IS_OFFSET
}

extern "C" void BaseParticle_construct_complete(BaseParticle *self, const ParticleBirth *birth)
{
    *(const void **)self = BaseParticle_vtable;
    Matrix_construct(&self->birthFrame.matrix);
    self->bornAtAge = birth->effectAge;
    self->bornAtTime = birth->effectTime;
    self->time = 0.0f;
    self->life = birth->life;
    self->birthFrame = birth->frame;
    self->origin = birth->origin;
    Vec flight = (Vec)birth->localDirection.quad;
    self->localDirection = (u128)__builtin_mips5900_vmulf(15, flight, birth->distanceScale, flight);
    flight = (Vec)birth->direction.quad;
    self->direction = (u128)__builtin_mips5900_vmulf(15, flight, birth->distanceScale, flight);

    const Emitter *emitter = (const Emitter *)birth->emitter->element;
    const EmitterSettings *settings = &emitter->emission;
    PICK_COURSE(self->distance, emitter->emission.distance);
    PICK_COURSE(self->size, settings->size);
    self->sizeScale = birth->sizeScale;
    PICK_COURSE(self->rotation, settings->rotationZ);
    *(ParticleColor *)&self->gravity = pickVector<&EmitterSettings::gravity, false>(settings);
    self->color = pickVector<&EmitterSettings::color, false>(settings);
    PICK_COURSE(self->worldShare, settings->worldShare);
    self->uvSpeed = birth->uvSpeed;
    if (settings->randomPicture) {
        s32 pictures = settings->textureColumns * settings->textureRows;
        self->firstPicture = (s32)(randomUnit() * pictures);
    } else {
        self->firstPicture = 0;
    }
}
