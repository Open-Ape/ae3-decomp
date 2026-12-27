/*
 * What the three kinds of particles have in common (BaseParticle): where a particle is at a time, how it is turned and which
 * picture it shows. Everything is calculated anew from its age; nothing but the age changes during its life. Four functions
 * stand in the folder particle.
 */
#include "game/effects/particle.h"

/* ---- The birth ---- */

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

/* The birth: called by the constructors of the three kinds for each new particle. It takes over what the emitter has prepared and
 * draws the random values from the settings. picture is not set here, but in each field. */
BaseParticle::BaseParticle(const ParticleBirth *birth)
{
    bornAtAge = birth->effectAge;
    bornAtTime = birth->effectTime;
    time = 0.0f;
    life = birth->life;
    birthFrame = birth->frame;
    origin = birth->origin;
    Vec flight = (Vec)birth->localDirection.quad;
    localDirection = (u128)__builtin_mips5900_vmulf(15, flight, birth->distanceScale, flight);
    flight = (Vec)birth->direction.quad;
    direction = (u128)__builtin_mips5900_vmulf(15, flight, birth->distanceScale, flight);

    const Emitter *emitter = (const Emitter *)birth->emitter->element;
    const EmitterSettings *settings = &emitter->emission;
    PICK_COURSE(distance, emitter->emission.distance);
    PICK_COURSE(size, settings->size);
    sizeScale = birth->sizeScale;
    PICK_COURSE(rotation, settings->rotationZ);
    *(ParticleColor *)&gravity = pickVector<&EmitterSettings::gravity, true>(settings);
    color = pickVector<&EmitterSettings::color, false>(settings);
    PICK_COURSE(worldShare, settings->worldShare);
    uvSpeed = birth->uvSpeed;
    if (settings->randomPicture) {
        s32 pictures = settings->textureColumns * settings->textureRows;
        firstPicture = (s32)(randomUnit() * pictures);
    } else {
        firstPicture = 0;
    }
}

/* ---- The life ---- */

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
}

/* The vector with 1 as w. */
static inline Vec asPoint(Vec v)
{
    VecWords high;
    /* matching device: packs the 1 beside z in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld((VecPairs)__builtin_mips5900_prot3w(high), (VecPairs)v);
}

static inline Vec sum(Vec a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return r;
}

/* A matrix with plain vectors as rows. */
struct Axes {
    Vec row[4];

    Axes() { Matrix_construct(this); }
    Axes(Vec x, Vec y, Vec z, Vec position) { row[0] = x; row[1] = y; row[2] = z; row[3] = position; }
    Axes &operator=(const Axes &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

static inline Axes operator*(const Axes &m, f32 factor)
{
    Axes r;
    r.row[0] = scale(m.row[0], factor);
    r.row[1] = scale(m.row[1], factor);
    r.row[2] = scale(m.row[2], factor);
    r.row[3] = scale(m.row[3], factor);
    return r;
}

static inline Axes operator+(const Axes &a, const Axes &b)
{
    Axes r;
    r.row[0] = sum(a.row[0], b.row[0]);
    r.row[1] = sum(a.row[1], b.row[1]);
    r.row[2] = sum(a.row[2], b.row[2]);
    r.row[3] = sum(a.row[3], b.row[3]);
    return r;
}

/* The value of a course at this time.
 * matching device: a macro, so that the numbers are addressed from the particle. */
#define VALUE_AT(course, time) evaluate((course).curve, time, (course).start, (course).change)

/* ParticleView with the frame of the emitter as plain vectors. */
struct ViewAxes {
    u8 unknown_00[0x10];
    Axes emitter;               /* 0x10 */
};

static inline Vec movedByEmitter(const ViewAxes *view, Vec v)
{
    Vec t, r;
    t = __builtin_mips5900_vmulbc(15, view->emitter.row[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, view->emitter.row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, view->emitter.row[2], v, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, view->emitter.row[3], v, 8, r);
    return r;
}

/* matching device: the same function with its result as a vector of floats. */
extern "C" Vec gravityAt(const BaseParticle *self, const ParticleView *view, f32 time) asm("BaseParticle_gravityAt");

/* The axes and the place of a particle. There are two answers: with worldShare 1 it flies from the place in the world where it
 * was born; with 0 it moves along with its emitter. Values between mix both. */
extern "C" void BaseParticle_getFrame(const BaseParticle *self, const ParticleView *view, Matrix *frame, f32 time)
{
    Axes *out = (Axes *)frame;
    f32 distance = VALUE_AT(self->distance, time);
    Vec gravity = gravityAt(self, view, time);
    Axes inWorld;
    f32 share = VALUE_AT(self->worldShare, time);
    if (share > 0.0f) {
        inWorld.row[0] = (Vec)self->birthFrame.matrix.row[0].quad;
        inWorld.row[1] = (Vec)self->birthFrame.matrix.row[1].quad;
        inWorld.row[2] = (Vec)self->birthFrame.matrix.row[2].quad;
        inWorld.row[3] = sum(asPoint(sum((Vec)self->origin.quad, scale((Vec)self->direction.quad, distance))), gravity);
        if (share == 1.0f) {
            *out = inWorld;
            return;
        }
    }
    const ViewAxes *axes = (const ViewAxes *)view;
    Axes withEmitter(axes->emitter.row[0], axes->emitter.row[1], axes->emitter.row[2],
                     sum(movedByEmitter(axes, asPoint(scale((Vec)self->localDirection.quad, distance))), gravity));
    if (share == 0.0f) {
        *out = withEmitter;
        return;
    }
    *out = withEmitter * (1.0f - share) + inWorld * share;
}

/* The same without the axes. */
extern "C" u128 BaseParticle_positionAt(const BaseParticle *self, const ParticleView *view, f32 time)
{
    f32 distance = VALUE_AT(self->distance, time);
    Vec gravity = gravityAt(self, view, time);
    Vec inWorld = vecUnit;
    f32 share = VALUE_AT(self->worldShare, time);
    if (share > 0.0f) {
        inWorld = sum(asPoint(sum((Vec)self->origin.quad, scale((Vec)self->direction.quad, distance))), gravity);
        if (share == 1.0f)
            return asBits(inWorld);
    }
    Vec withEmitter = sum(movedByEmitter((const ViewAxes *)view, asPoint(scale((Vec)self->localDirection.quad, distance))),
                          gravity);
    if (share == 0.0f)
        return asBits(withEmitter);
    return asBits(asPoint(sum(scale(withEmitter, 1.0f - share), scale(inWorld, share))));
}

/* The number without its fraction. */
static inline f32 wholeNumber(f32 number)
{
    /* matching device: the whole number is made in the floating-point unit. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(number) : "f"(number));
    return number;
}

/* The turn of the picture for particles that lie flat, around the y axis. */
extern "C" void BaseParticle_getTurnY(const BaseParticle *self, Matrix *out, f32 time)
{
    f32 angle = VALUE_AT(self->rotation, time) * 3.14159274f * 2.0f;      /* "PtRotZ" counts in full turns */
    angle -= wholeNumber(angle / 6.28318548f) * 6.28318548f;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    out->row[0].quad = x;
    out->row[1].quad = y;
    out->row[2].quad = z;
    out->row[3].quad = position;
}

/* The turn for particles that face the camera, around the z axis. */
extern "C" void BaseParticle_getTurnZ(const BaseParticle *self, Matrix *out, f32 time)
{
    f32 angle = VALUE_AT(self->rotation, time) * 3.14159274f * 2.0f;      /* "PtRotZ" counts in full turns */
    angle -= wholeNumber(angle / 6.28318548f) * 6.28318548f;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, s, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    out->row[0].quad = x;
    out->row[1].quad = y;
    out->row[2].quad = z;
    out->row[3].quad = position;
}

/* Called for each particle when an emitter is drawn. age: the age of the whole effect, at the moment that is drawn. */
extern "C" void BaseParticle_draw(BaseParticle *self, const ParticleView *view, f32 age)
{
    if (self->life != 0.0f)
        self->draw(view, (age - self->bornAtAge) / self->life);
}
