/*
 * The emitter whose particles are single pictures (see sprite_emitter.h), in three classes as for all emitters:
 *   SpriteEmitter         the description out of the file, with its settings
 *   RunningSpriteEmitter  made of it when its time comes in a playing effect
 *   SpriteParticle        one picture
 */
#include "game/effects/sprite_emitter.h"

extern "C" {
extern const void *SpriteEmitter_vtable[], *SpriteParticle_vtable[];
}

/* matching device: without throw() the compiler does not test the place for 0. */
inline void *operator new(__SIZE_TYPE__, SpriteSettings *place) { return place; }

/* Registers the only setting. */
SpriteSettings::SpriteSettings()
{
    add(this, new ByteParameter(EffectName("PtDirectional"), &directional.value, 0, 1, 1, 0));
}

extern "C" {

static inline void construct(SpriteEmitter *self, const simd::Octaword *name)
{
    Emitter_construct_base(self, name, "SpriteEmitter");
    *(const void ***)self = SpriteEmitter_vtable;
    new (settingsOf(self)) SpriteSettings;
}

void SpriteEmitter_construct_base(SpriteEmitter *self, const simd::Octaword *name)
{
    construct(self, name);
}

/* Called while a file of an effect is read, for each <Element> of this class. */
void SpriteEmitter_construct(SpriteEmitter *self, const simd::Octaword *name)
{
    construct(self, name);
}

static inline void destruct(SpriteEmitter *self)
{
    EmitterDestructor last(self);
    *(const void ***)self = SpriteEmitter_vtable;
    settingsOf(self)->SpriteSettings::~SpriteSettings();
}

void SpriteEmitter_destruct_base(SpriteEmitter *self)
{
    destruct(self);
}

void SpriteEmitter_destruct(SpriteEmitter *self)
{
    destruct(self);
}

void SpriteEmitter_delete(SpriteEmitter *self)
{
    *(const void ***)self = SpriteEmitter_vtable;
    settingsOf(self)->SpriteSettings::~SpriteSettings();
    Emitter_destruct_base(self);
    operator delete(self);
}

/* The copy constructor of SpriteEmitter. */
struct SpriteEmitterCopy {
    u8 object[sizeof(SpriteEmitter)];

    SpriteEmitterCopy(const SpriteEmitter &from)
    {
        SpriteEmitter *self = (SpriteEmitter *)this;
        Element_constructCopy(self, &from);
        *(const void ***)self = Emitter_vtable;
        EmitterSettings_construct(&self->emission);
        Emitter_assign(self, &from);
        *(const void ***)self = SpriteEmitter_vtable;
        new (settingsOf(self)) SpriteSettings;
        if (self != &from) {
            /* matching device: PaddedByte's own operator = would read the value after the three unused bytes. */
            PaddedByte *to = &settingsOf(self)->directional;
            const PaddedByte *old = &settingsOf(&from)->directional;
            u8 on = old->value;
            to->filling = old->filling;
            to->value = on;
        }
    }
};

/* A copy with another name. No caller is known; probably it was for the effects editor. */
SpriteEmitter *SpriteEmitter_clone(const SpriteEmitter *self, const simd::Octaword &name)
{
    SpriteEmitter *copy = (SpriteEmitter *)new SpriteEmitterCopy(*self);
    if (copy)
        copy->name = name;
    return copy;
}

/* Called when the birth time of the emitter has come in a playing effect. 0 if there is no memory. */
RunningElement *SpriteEmitter_start(SpriteEmitter *self, RunningEffect *effect)
{
    void *place = effectHeap_allocate(sizeof(RunningSpriteEmitter));
    return place ? new (place) RunningSpriteEmitter(effect, self, MOST_PARTICLES) : 0;
}

/* Called for each tag inside <Element>: sets the value with this name. */
s32 SpriteEmitter_read(SpriteEmitter *self, const simd::Octaword *name, ParameterText *text)
{
    s32 state;
    if (Emitter_read(self, name, text) & EFFECT_FAILED)
        state = ParameterSet_read(settingsOf(self), name, text) ? 0 : EFFECT_FAILED;
    else
        state = 0;
    return state;
}

/* Called when all settings are read: gets the texture. */
s32 SpriteEmitter_load(SpriteEmitter *self)
{
    /* matching device: the register and the empty asm hide that the bit is already the answer. */
    register s32 failed asm("t7") = Emitter_load(self) & EFFECT_FAILED;
    asm("" : "+r"(failed));
    return failed ? EFFECT_FAILED : 0;
}

void SpriteEmitter_releaseParameters(SpriteEmitter *self)
{
    ParameterSet_clear(settingsOf(self));
    Emitter_releaseParameters(self);
}

}

RunningSpriteEmitter::RunningSpriteEmitter(RunningEffect *effect, Emitter *emitter, s32 mostParticles)
    : RunningEmitter(effect, emitter, mostParticles)
{
}

RunningSpriteEmitter::~RunningSpriteEmitter()
{
}

/* Called by the emitter for each particle that is due. */
Particle *RunningSpriteEmitter::makeParticle(ParticleBirth *birth)
{
    SpriteParticle *place = (SpriteParticle *)effectHeap_allocate(sizeof(SpriteParticle));
    SpriteParticle *made;
    if (place) {
        /* The constructor of SpriteParticle. */
        BaseParticle_construct(place, birth);
        made = place;
        *(const void ***)place = SpriteParticle_vtable;
    } else {
        made = 0;
    }
    return (Particle *)made;
}

/* Called by the emitter in each field for each of its particles. */
void SpriteParticle::draw(const ParticleView *view, f32 time)
{
    if (life == 0.0f)
        return;
    if (!settingsOf((const SpriteEmitter *)view->element)->directional.value)
        SpriteParticle_drawFacing(this, view, time);
    else
        SpriteParticle_drawDirectional(this, view, time);
}

/* ---- Drawing ---- */

/*
 * The size and the color of a sprite at this time of its life: "PtSize" times "PtSizeScl", and "PtColor1".
 * matching device: these are ParticleFloat::at, ParticleColor::at and atByCalls (particle.h) once more. Here the numbers that are
 * used first have to be addressed from the particle and not from its course.
 */
static inline f32 sizeAt(const SpriteParticle *self, f32 time)
{
    return evaluate(self->size.curve, time, self->size.start, self->size.change) * self->sizeScale;
}

/* As ParticleColor::at, but the vector is made in place. */
static inline u128 colorInPlace(SpriteParticle *self, f32 time)
{
    ParticleColor *color = &self->color;
    f32 red = evaluate(&self->color.curves[0], time, getX(self->color.start.quad), simd_getX(self->color.change.quad));
    f32 greenChange = simd_getY(color->change.quad);
    f32 green = EffectCurve_evaluate(&color->curves[1], time, laneY(color->start.quad), greenChange);
    f32 blueChange = simd_getZ(color->change.quad);
    f32 blue = EffectCurve_evaluate(&color->curves[2], time, laneZ(color->start.quad), blueChange);
    f32 alphaChange = Vector_getW(color->change.quad);
    f32 alpha = EffectCurve_evaluate(&color->curves[3], time, laneW(color->start.quad), alphaChange);
    return makeVec(red, green, blue, alpha);
}

/* As ParticleColor::atByCalls. */
static inline u128 colorByCalls(SpriteParticle *self, f32 time)
{
    ParticleColor *color = &self->color;
    f32 red = evaluate(&self->color.curves[0], time, getX(self->color.start.quad), simd_getX(self->color.change.quad));
    f32 greenChange = simd_getY(color->change.quad);
    f32 green = EffectCurve_evaluate(&color->curves[1], time, simd_getY(color->start.quad), greenChange);
    f32 blueChange = simd_getZ(color->change.quad);
    f32 blue = EffectCurve_evaluate(&color->curves[2], time, simd_getZ(color->start.quad), blueChange);
    f32 alphaChange = Vector_getW(color->change.quad);
    f32 alpha = EffectCurve_evaluate(&color->curves[3], time, Vector_getW(color->start.quad), alphaChange);
    return simd_Vector_make(red, green, blue, alpha);
}

/* Hands the square to the graphics and counts it. */
static inline void drawSquare(EffectGraphics *graphics, const EffectQuad *quad, const Matrix *world)
{
    graphics->drawQuad(quad, world);
    graphics->drawn++;
}

/*
 * Draws a sprite that faces the camera: the square has the axes of the camera, turned by "PtRotZ" around the line of sight. Its
 * side is "PtSize" times the size of the effect.
 */
extern "C" void SpriteParticle_drawFacing(SpriteParticle *self, const ParticleView *view, f32 time)
{
    const EmitterSettings *emission = &view->element->emission;
    f32 size = sizeAt(self, time);
    f32 half = size * view->meanScale * 0.5f;

    Matrix rotation;
    BaseParticle_getTurnZ(self, &rotation, time);
    const Matrix *camera = &effects_graphics->cameraAxes;
    Matrix axes;
    Matrix_multiply(&axes, camera, &rotation);
    f32 depthOffset = -size * view->effect->depthShift;

    /* matching device: declared here for their places on the stack; as plain numbers, because these have no constructors. */
    u128 corners[4], world[4];
    EffectQuad quad;
    u128 unused[1], colors[1];
    u128 color = colorInPlace(self, time);
    unused[0] = color;      /* a copy that nobody reads */
    /* matching device: both stores use the one packed value. */
    asm("" : "+r"(color));
    colors[0] = color;

    /* matching device: the empty loop of the constructor of the corners. */
    for (s32 i = 3; i != -1; --i) {
    }
    corners[0] = makeVec(-half, half, 0.0f, 1.0f);
    corners[1] = makeVec(-half, -half, 0.0f, 1.0f);
    corners[2] = makeVec(half, half, 0.0f, 1.0f);
    corners[3] = makeVec(half, -half, 0.0f, 1.0f);
    __builtin_memcpy(world, &axes, sizeof(world));
    world[3] = withW(BaseParticle_positionAt(self, view, time), 1.0f);

    EffectGraphics *graphics = effects_graphics;
    s32 blendType = emission->blendType;
    EffectTexture *texture = emission->texture;
    quad.corners = (simd::Vector *)corners;
    quad.texture = texture;
    quad.picture = self->picture;
    quad.colorCount = 1;
    quad.colors = (simd::Vector *)colors;
    quad.blendType = blendType;
    quad.depthOffset = depthOffset;
    drawSquare(graphics, &quad, (Matrix *)world);
}

/* EffectQuad (graphics.h) with a constructor, and a place for it on the stack.
 * matching device: the const member makes the compiler store the picture before the corners. */
struct SpriteQuad {
    simd::Vector *corners;
    EffectTexture *texture;
    const f32 *const picture;
    s32 colorCount;
    simd::Vector *colors;
    s32 blendType;
    f32 depthOffset;

    SpriteQuad(simd::Vector *colorsOf, f32 depth, s32 blend, simd::Vector *cornersOf, EffectTexture *shown, s32 count,
               const f32 *part)
        : corners(cornersOf), texture(shown), picture(part), colorCount(count), colors(colorsOf), blendType(blend),
          depthOffset(depth)
    {
    }
};
struct QuadPlace {
    u128 room[2];
};
inline void *operator new(__SIZE_TYPE__, QuadPlace *place) { return place; }

/* The corners of a sprite that lies flat, before it gets its size. They are the same for all and made at the first use. */
struct FlatSquare {
    u128 corners[4];

    FlatSquare()
    {
        corners[0] = makeVec(1.0f, 0.0f, -1.0f, 1.0f);
        corners[1] = makeVec(1.0f, 0.0f, 1.0f, 1.0f);
        corners[2] = makeVec(-1.0f, 0.0f, -1.0f, 1.0f);
        corners[3] = makeVec(-1.0f, 0.0f, 1.0f, 1.0f);
    }
};

/* A matrix that only changes the size. */
static inline void setScaling(Matrix &m, f32 x, f32 y, f32 z)
{
    /* matching device: the register for the three sizes. */
    register Vec size asm("vf1") = (Vec)makeVec(x, y, z, 0.0f);
    Vec zAxis = __builtin_mips5900_vsub(11, size, size, size);
    Vec yAxis = __builtin_mips5900_vsub(13, size, size, size);
    Vec xAxis = __builtin_mips5900_vsub(14, size, size, size);
    m.row[0].quad = (u128)xAxis;
    m.row[1].quad = (u128)yAxis;
    m.row[2].quad = (u128)zAxis;
    m.row[3].quad = (u128)vecUnit;
}

/*
 * Draws a sprite that lies flat: in the plane of x and z of the emitter, turned by "PtRotZ" around y. "PtSize" is
 * only half of its side: with the same settings it is twice as large as a sprite that faces the camera. It also takes over the
 * size of the emitter ("Scale"), and not only that of the effect.
 */
extern "C" void SpriteParticle_drawDirectional(SpriteParticle *self, const ParticleView *view, f32 time)
{
    Matrix world;
    BaseParticle_getTurnY(self, &world, time);
    f32 size = sizeAt(self, time);
    Matrix scaling;
    setScaling(scaling, size, size, size);
    Matrix_multiply(&world, &scaling, &world);
    Matrix place;
    BaseParticle_getFrame(self, view, &place, time);
    world = place * world;

    static FlatSquare square;

    f32 depthOffset = -size * view->effect->depthShift;
    QuadPlace quadPlace;
    u128 unused[1], colors[1];
    u128 color = colorByCalls(self, time);
    const Emitter *element = view->element;
    EffectTexture *texture = element->emission.texture;
    /* matching device: no code; the color is stored after the element is read. */
    asm("" : "=r"(color) : "0"(color), "r"(element));
    colors[0] = color;
    unused[0] = color;
    const SpriteQuad *quad = new (&quadPlace) SpriteQuad((simd::Vector *)colors, depthOffset, element->emission.blendType,
                                                         (simd::Vector *)square.corners, texture, 1, self->picture);
    drawSquare(effects_graphics, (const EffectQuad *)quad, &world);
}

/*
 * This file has its own copy of the function (emitter.cpp has the one that is used): in the original it is probably an inline
 * function of a header. Only the constant 1.0 of this copy is left in the executable, behind that of
 * SpriteParticle_drawDirectional.
 * matching device: the section is where the compiler puts inline functions; written as inline, the constant would come later.
 */
extern "C" f32 EffectCurve_evaluate(const EffectCurve *curve, f32 time, f32 start, f32 change)
    __attribute__((weak, section(".gnu.linkonce.t.EffectCurve_evaluate")));
f32 EffectCurve_evaluate(const EffectCurve *curve, f32 time, f32 start, f32 change)
{
    return evaluate(curve, time, start, change);
}
