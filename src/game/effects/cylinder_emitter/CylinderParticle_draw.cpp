/*
 * How a ring is drawn. This function stands apart from cylinder_emitter.cpp because it needs one more option.
 * matching device: -fforce-addr, for the addresses of the courses.
 */
#include "game/effects/cylinder_emitter.h"

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
}

/* A corner of a quad, and its color. */
struct Corner {
    u128 quad;
};
struct CornerColor {
    Vec value;

    CornerColor() {}
    CornerColor(u128 color) : value((Vec)color) {}
};

/* EffectGraphics::drawQuad as a plain function, and its place in the table. */
typedef void (*DrawQuad)(EffectGraphics *, const EffectQuad *, const Matrix *);
enum { PLACE_OF_DRAW_QUAD = 8 };

struct WithTable {
    void **functions;
};

/* EffectQuad (graphics.h).
 * matching device: with the addresses as plain words the compiler keeps their stores apart from the reading of the table. */
struct WordQuad {
    s32 corners;
    s32 texture;
    f32 *picture;
    s32 colorCount;
    s32 colors;
    s32 blendType;
    f32 depthOffset;
};

/* A turn around the y axis; the angle in radians. */
static inline void setTurnAroundY(Matrix &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = position;
}

/*
 * Draws the ring: a wall of `sides` quads around the y axis. Bottom and top edge each have their own radius, height and color.
 * The two edges of a quad are turned on by one side in each step.
 */
void CylinderParticle::draw(const ParticleView *view, f32 time)
{
    if (life == 0.0f)
        return;
    Matrix rotation;
    BaseParticle_getTurnY(this, &rotation, time);

    CornerColor colors[4];
    Corner corners[4];
    colors[1] = colors[3] = CornerColor(color.at(time));
    {
        VecWords top = secondColor.atByCalls(time);
        CornerColor unused;
        /* matching device: volatile keeps the store into the temporary and both copies. */
        *(volatile VecWords *)&unused = top;
        *(volatile VecWords *)&colors[0] = top;
        *(volatile s128 *)&colors[2] = (s128)top;
    }

    f32 bottomRadius = size.at(time) * sizeScale;
    f32 topRadiusNow = topRadius.at(time) * sizeScale;
    f32 bottomY = bottomHeight.at(time) * sizeScale;
    f32 topY = topHeight.at(time) * sizeScale;
    Vec bottomPoint = moved(rotation, asVec(makeVec(0.0f, bottomY, bottomRadius, 1.0f)));
    Vec topPoint = moved(rotation, asVec(makeVec(0.0f, topY, topRadiusNow, 1.0f)));

    CylinderEmitter *emitter = (CylinderEmitter *)view->element;
    EmitterSettings *emission = &emitter->emission;
    /* matching device: the empty loop of the constructor of the corners. */
    for (s32 i = 3; i-- != 0;) {
    }
    corners[1].quad = (u128)bottomPoint;
    corners[0].quad = (u128)topPoint;
    s32 sides = settingsOf(emitter)->sides.value;
    f32 width = picture[2] - picture[0];
    f32 depthOffset = -bottomRadius * view->effect->depthShift;
    f32 done = 0.0f;                    /* the part of the way around */
    f32 step = 6.2831855f / sides;      /* the angle of one side */
    Matrix turn;
    setTurnAroundY(turn, step);
    Matrix world;
    BaseParticle_getFrame(this, view, &world, time);
    f32 part[4];
    WordQuad quad;

    for (s32 i = 0; i < sides;) {
        corners[3].quad = asBits(moved(turn, asVec(corners[1].quad)));
        part[0] = picture[0] + width * done;
        /* matching device: the graphics are read before the next part is calculated. */
        EffectGraphics *graphics = *(EffectGraphics *volatile *)&effects_graphics;
        /* matching device: the registers keep part and product apart. */
        register f32 next asm("$f4") = (f32)++i / sides;
        done = next;
        corners[2].quad = asBits(moved(turn, asVec(corners[0].quad)));
        register f32 product asm("$f5") = width * next;
        part[2] = picture[0] + product;
        void *function = ((WithTable *)graphics)->functions;
        /* matching device: leaves f0 free for both reads of the left side. */
        register f32 upper asm("$f1") = picture[1];
        part[1] = upper;
        quad.picture = part;
        s32 texture = *(s32 *)&emission->texture;
        /* matching device: this store comes before the blend type is read. */
        *(volatile f32 *)&part[3] = picture[3];
        s32 blendType = emission->blendType;
        quad.corners = (s32)corners;
        quad.colorCount = 4;
        quad.texture = texture;
        quad.colors = (s32)colors;
        function = ((void **)function)[PLACE_OF_DRAW_QUAD];
        quad.depthOffset = depthOffset;
        quad.blendType = blendType;
        ((DrawQuad)function)(graphics, (EffectQuad *)&quad, &world);
        graphics->drawn++;
        corners[1] = corners[3];
        corners[0] = corners[2];
    }
}
