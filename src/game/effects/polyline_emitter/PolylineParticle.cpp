/*
 * One line of a PolylineEmitter (see polyline_emitter.h): how it begins, how it remembers where it has been, and how it is drawn.
 * This class stands apart from polyline_emitter.cpp because of the constants of PolylineParticle_drawLine, which have to be the
 * last ones of a file for the comparison with the original.
 */
#include "game/effects/polyline_emitter.h"

extern "C" {
extern const void *PolylineParticle_vtable[];
f32 fastSin(f32);
f32 fastCos(f32);
/* The constructor of Matrix for rows that are integers. */
void Matrix_fromRows(Matrix *self, u128 x, u128 y, u128 z, u128 position) asm("_ZN6MatrixC1EU8__vectoriS0_S0_S0_");
}

/* The line begins without a past: nothing is drawn before the first place is begun. */
static inline void construct(PolylineParticle *self, const ParticleBirth *birth, bool onesInPlace)
    __attribute__((always_inline));
static inline void construct(PolylineParticle *self, const ParticleBirth *birth, bool onesInPlace)
{
    BaseParticle_construct(self, birth);
    *(const void ***)self = PolylineParticle_vtable;
    self->newest = 0;
    self->fieldsLeft = 1;
    self->stepped = 0;
    self->recorded = 0;
    const PolylineEmitterParts *emitter = (const PolylineEmitterParts *)birth->element;
    self->history = emitter->own.history.value;
    self->historyStep = emitter->own.historyStep.value;
    /* matching device: volatile keeps this byte in front of the call. */
    self->divisions = *(const volatile u8 *)&emitter->own.divisions.value;
    s32 places = self->history + 1;
    self->places = (PolylinePlace *)effectHeap_allocate(places * sizeof(PolylinePlace));
    self->secondColor = pickSecondColor(emitter, onesInPlace);
}

/* The two copies of the constructor are not quite the same. */
extern "C" void PolylineParticle_construct_base(PolylineParticle *self, const ParticleBirth *birth)
{
    construct(self, birth, true);
}

extern "C" void PolylineParticle_construct(PolylineParticle *self, const ParticleBirth *birth)
{
    construct(self, birth, false);
}

PolylineParticle::~PolylineParticle()
{
    effectHeap_release(places);
}

/* Called in each field: if the particle has moved since the last time, it may be time to keep the present place and to begin
 * the next one. Then the line is drawn. */
void PolylineParticle::draw(const ParticleView *view, f32 time)
{
    if ((s32)places == 0)
        return;
    if (life == 0.0f)
        return;
    if (history == 0)
        return;
    if (stepped) {
        stepped = 0;
        s32 fields = fieldsLeft;
        if (fields == 0) {
            recorded++;
            newest++;
            if (history < newest)
                newest = 0;
            fields = historyStep;
        } else {
            fields--;
        }
        fieldsLeft = fields;
    }
    PolylineParticle_drawLine(this, *view, settingsOf((const PolylineEmitter *)view->element)->directional != 0, time);
}

/* ---- Drawing ---- */

/* A corner of a quad or its color. */
struct Corner {
    u128 quad;

    Corner() {}
    Corner(u128 from) { quad = from; }
    Corner &operator=(const Corner &from) { quad = from.quad; return *this; }
    const Vec &vec() const { return *(const Vec *)this; }
};

/* EffectGraphics::drawQuad as a plain function, and its place in the table. */
typedef void (*DrawQuad)(EffectGraphics *, const EffectQuad *, const Matrix *);
enum { PLACE_OF_DRAW_QUAD = 8 };

struct WithTable {
    DrawQuad *functions;
};

/* EffectQuad (graphics.h) with a constructor that fills it in the original's order. The texture is a plain number here. */
struct LineQuad {
    Corner *corners;
    s32 texture;
    f32 *picture;
    s32 colorCount;
    Corner *colors;
    s32 blendType;
    f32 depthOffset;

    LineQuad(Corner *corners_, s32 texture_, f32 *picture_, s32 colorCount_, Corner *colors_, s32 blendType_, f32 depthOffset_)
    {
        picture = picture_;
        corners = corners_;
        texture = texture_;
        colorCount = colorCount_;
        blendType = blendType_;
        colors = colors_;
        depthOffset = depthOffset_;
    }
};

static inline Vec minus(Vec a, Vec b) { Vec r; return __builtin_mips5900_vsub(15, a, b, r); }
static inline Vec plus(Vec a, Vec b) { Vec r; return __builtin_mips5900_vadd(15, a, b, r); }
static inline Vec times(Vec v, f32 factor) { Vec r; return __builtin_mips5900_vmulf(15, v, factor, r); }

/* A point moved by a matrix, as moved in particle.h.
 * matching device: the rows go through a function, which gives them registers of their own. */
static inline Vec movedBy(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, asVec(m.row[0].quad), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.row[1].quad), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.row[2].quad), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, asVec(m.row[3].quad), v, 8, v);
}

/* A turn around the z axis; the angle in radians. */
static inline void setTurnAroundZ(Matrix &m, f32 angle) __attribute__((always_inline));
static inline void setTurnAroundZ(Matrix &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, s, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = position;
}

/*
 * For a band that faces the camera: from its middle to its edge at one place, across the direction to the newer place next to
 * it and across the z axis of the camera. The answer is turned by "PtRotZ" as well; the turn is around the z axis of the
 * world, which looks like a mistake of the original (it is right only for a camera that looks along z).
 */
static inline Vec toEdge(u128 middle, u128 widthAndTurn, u128 &newer, u128 cameraZ) __attribute__((always_inline));
static inline Vec toEdge(u128 middle, u128 widthAndTurn, u128 &newer, u128 cameraZ)
{
    Vec way = minus(asVec(newer), asVec(middle));
    Vec d = __builtin_mips5900_vmul(15, way, way, way);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1));
    f32 halfWidth;
    /* matching device: the x of the vector; the unused input keeps this behind the division. */
    asm("sll %0,%1,0" : "=r"(halfWidth) : "r"(widthAndTurn), "j"(d));
    d = __builtin_mips5900_vmulf(15, way, inverse, d);
    newer = middle;
    u128 across = asBits(times(cross(d, asVec(cameraZ)), halfWidth));
    Matrix turn;
    setTurnAroundZ(turn, getY(widthAndTurn));
    return movedBy(turn, asVec(across));
}

/* "PtColor1" and "PtColor2" at a time. They are ParticleColor::at and atByCalls (particle.h).
 * matching device: written once more, because the red is read directly from the particle here. */
static inline u128 frontColor(PolylineParticle *self, f32 time)
{
    ParticleColor *course = &self->color;
    f32 red = evaluate(&self->color.curves[0], time, getX(self->color.start.quad), simd_getX(self->color.change.quad));
    f32 greenChange = simd_getY(course->change.quad);
    f32 green = EffectCurve_evaluate(&course->curves[1], time, laneY(course->start.quad), greenChange);
    f32 blueChange = simd_getZ(course->change.quad);
    f32 blue = EffectCurve_evaluate(&course->curves[2], time, laneZ(course->start.quad), blueChange);
    f32 alphaChange = Vector_getW(course->change.quad);
    f32 alpha = EffectCurve_evaluate(&course->curves[3], time, laneW(course->start.quad), alphaChange);
    return simd_Vector_make(red, green, blue, alpha);
}
static inline u128 endColor(PolylineParticle *self, f32 time)
{
    u128 start = self->secondColor.start.quad;
    /* matching device: the red is read after the first color is stored. */
    asm("" : "+r"(start));
    f32 redStart = getX(start);
    ParticleColor *course = &self->secondColor;
    f32 red = evaluate(&self->secondColor.curves[0], time, redStart, simd_getX(self->secondColor.change.quad));
    f32 greenChange = simd_getY(course->change.quad);
    f32 green = EffectCurve_evaluate(&course->curves[1], time, simd_getY(course->start.quad), greenChange);
    f32 blueChange = simd_getZ(course->change.quad);
    f32 blue = EffectCurve_evaluate(&course->curves[2], time, simd_getZ(course->start.quad), blueChange);
    f32 alphaChange = Vector_getW(course->change.quad);
    f32 alpha = EffectCurve_evaluate(&course->curves[3], time, Vector_getW(course->start.quad), alphaChange);
    return simd_Vector_make(red, green, blue, alpha);
}

/* The two edges of the band at the place number at / 2, going back in time from call to call.
 * matching device: a macro, because the original has it twice in place. */
#define GET_EDGES(LEFT, RIGHT)                                                                                      \
    if (directional) {                                                                                              \
        LEFT.quad = vectors[at].quad;                                                                               \
        RIGHT.quad = vectors[at + 1].quad;                                                                          \
    } else {                                                                                                        \
        u128 middle = vectors[at].quad;                                                                             \
        u128 widthAndTurn = vectors[at + 1].quad;                                                                   \
        Vec offset = toEdge(middle, widthAndTurn, newer, cameraZ);                                                  \
        LEFT.quad = asBits(minus(asVec(middle), offset));                                                           \
        RIGHT.quad = asBits(plus(asVec(middle), offset));                                                           \
    }

/* The same field each time it is used, because the calls between could change it. */
#define vectors ((Corner *)self->places)

/* A matrix without the constructor that does nothing. */
struct Rows {
    u128 row[4];
};

/* A curve through four points p0 to p3: with (t^3, t^2, t, 1) moved by this matrix as their weights it runs from p1 to p2
 * (Catmull-Rom). */
struct CurveWeights : Rows {
    CurveWeights()
    {
        Matrix_fromRows((Matrix *)this, makeVec(-0.5f, 1.5f, -1.5f, 0.5f), makeVec(1.0f, -2.5f, 2.0f, -0.5f),
                        makeVec(-0.5f, 0.0f, 0.5f, 0.0f), makeVec(0.0f, 1.0f, 0.0f, 0.0f));
    }
};
/* For the last part of the line, which has no p3. */
struct LastCurveWeights : Rows {
    LastCurveWeights()
    {
        Matrix_fromRows((Matrix *)this, makeVec(0.0f, 0.0f, 0.0f, 0.0f), makeVec(0.5f, -1.0f, 0.5f, 0.0f),
                        makeVec(-0.5f, 0.0f, 0.5f, 0.0f), makeVec(0.0f, 1.0f, 0.0f, 0.0f));
    }
};

/*
 * Enters where the particle is now as its newest place. Then the band is drawn from there back to the oldest place, with
 * `divisions` quads between two places. The color goes evenly from "PtColor1" at the particle to "PtColor2" at the end; the
 * picture is stretched over the whole line.
 */
extern "C" void PolylineParticle_drawLine(PolylineParticle *self, const ParticleView &view, bool directional, f32 time)
{
    static CurveWeights spline;
    static LastCurveWeights last;
    Matrix world = view.frame.matrix;
    world.row[3].quad = BaseParticle_positionAt(self, &view, time);

    /* Two vectors for each place. */
    s32 at = self->newest * 2;
    f32 halfWidth = evaluate(self->size.curve, time, self->size.start, self->size.change) * self->sizeScale * 0.5f;
    if (directional) {
        Matrix turn;
        BaseParticle_getTurnZ(self, &turn, time);
        Matrix turned;
        Matrix_multiply(&turned, &world, &turn);
        Vec x = asVec(turned.row[0].quad), y = asVec(turned.row[1].quad), z = asVec(turned.row[2].quad);
        Vec position = asVec(turned.row[3].quad);
        world.row[0].quad = asBits(x);
        world.row[1].quad = asBits(y);
        world.row[2].quad = asBits(z);
        world.row[3].quad = asBits(position);
        vectors[at].quad = asBits(movedBy(world, asVec(makeVecHighFirst(0.0f, -halfWidth, 0.0f, 1.0f))));
        vectors[at + 1].quad = asBits(movedBy(world, asVec(makeVecHighFirst(0.0f, halfWidth, 0.0f, 1.0f))));
    } else {
        vectors[at].quad = world.row[3].quad;
        /* "PtRotZ" is in full turns. */
        f32 angle = evaluate(self->rotation.curve, time, self->rotation.start, self->rotation.change) * 3.1415927410125732f;
        angle += angle;
        f32 turns = angle / 6.2831854820251465f;
        /* matching device: cuts off the fraction, in the register of the number. */
        asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(turns));
        vectors[at + 1].quad = makeVecHighFirst(halfWidth * view.meanScale, angle - turns * 6.2831854820251465f, 0.0f, 0.0f);
    }

    s32 parts = self->history;
    if (self->recorded < parts)
        parts = self->recorded;
    if (parts <= 0)
        return;

    /* The corners are in the world already. */
    Matrix unmoved;
    VecPairs zero = (VecPairs)(u128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    unmoved.row[0].quad = (u128)x;
    unmoved.row[1].quad = (u128)y;
    unmoved.row[2].quad = (u128)__builtin_mips5900_prot3w(x);
    unmoved.row[3].quad = (u128)w;

    s32 divisions = self->divisions;
    f32 depthOffset = -halfWidth * view.effect->depthShift;
    s32 quads = divisions * parts;
    u128 cameraZ = effects_graphics->cameraAxes.row[2].quad;
    /* left and right: the edges at four places one after the other, for the curve between the second and the third. */
    Corner colors[4], corners[4], left[4], right[4];

    Corner start;
    Corner *startOut = &start;
    startOut->quad = frontColor(self, time);
    u128 color = start.quad;
    Vec first = asVec(start.quad);
    Corner end;
    Corner *endOut = &end;
    endOut->quad = endColor(self, time);
    Vec colorStep = times(minus(end.vec(), first), 1.0f / (f32)quads);

    /* In front of the newest place there is none: the way from the one before is continued. */
    s32 before = at - 2;
    if (before < 0)
        before = parts * 2;
    Vec newest = asVec(vectors[at].quad);
    u128 newer = asBits(plus(newest, minus(newest, asVec(vectors[before].quad))));

    /* matching device: the register, so that 3 is loaded first. */
    register s32 three asm("t5") = 3;
    s32 count = 2;
    if (parts >= 2)
        count = three;
    for (s32 i = 1; i <= count; ++i) {
        GET_EDGES(left[i], right[i])
        at -= 2;
        if (at < 0)
            at = parts * 2;
    }
    if (parts < 2) {
        left[3] = left[2];
        right[3] = right[2];
    }
    corners[2] = left[0] = left[1];
    corners[3] = right[0] = right[1];
    /* matching device: as vectors, which is another type for the compiler than Corner. */
    *(Vec *)&colors[3] = *(Vec *)&colors[2] = first;

    Matrix *weights = (Matrix *)&spline;
    for (s32 part = 0; part < parts; ++part) {
        if (part >= parts - 1)
            weights = (Matrix *)&last;
        for (s32 i = 0; i < divisions; ++i) {
            Vec leftEnd, rightEnd;
            if (divisions < 2) {
                leftEnd = left[2].vec();
                rightEnd = right[2].vec();
            } else {
                f32 t = (f32)(i + 1) / divisions;
                Vec weight = movedBy(*weights, asVec(makeVecHighFirst(t * t * t, t * t, t, 1.0f)));
                Matrix leftPoints(left[0].vec(), left[1].vec(), left[2].vec(), left[3].vec());
                leftEnd = movedBy(leftPoints, weight);
                Matrix rightPoints(right[0].vec(), right[1].vec(), right[2].vec(), right[3].vec());
                rightEnd = movedBy(rightPoints, weight);
            }
            corners[0] = corners[2];
            corners[1] = corners[3];
            corners[2].quad = asBits(leftEnd);
            corners[3].quad = asBits(rightEnd);
            colors[0] = colors[2];
            colors[1] = colors[3];
            color = asBits(plus(asVec(color), colorStep));
            colors[3].quad = colors[2].quad = color;

            f32 picture[4];
            f32 width = self->picture[2] - self->picture[0];
            picture[0] = self->picture[0] + width * ((part * divisions + i) / (f32)quads);
            picture[1] = self->picture[1];
            picture[2] = self->picture[0] + width * ((part * divisions + i + 1) / (f32)quads);
            picture[3] = self->picture[3];

            s32 texture = *(s32 *)&view.element->emission.texture;
            /* matching device: the texture is read before the blend type. */
            asm("" : "+r"(texture));
            s32 blendType = view.element->emission.blendType;
            LineQuad quad(corners, texture, picture, 4, colors, blendType, depthOffset);
            EffectGraphics *graphics = effects_graphics;
            DrawQuad *table = ((WithTable *)graphics)->functions;
            /* matching device: the empty asm statements and the register keep the original order: blend type, table, quad,
             * call. */
            asm("" : "+r"(table) : "r"(blendType));
            register DrawQuad *functions asm("t4") = table;
            DrawQuad drawQuad = functions[PLACE_OF_DRAW_QUAD];
            asm("" : "+r"(graphics) : "r"(drawQuad));
            drawQuad(graphics, (EffectQuad *)&quad, &unmoved);
            ++graphics->drawn;
        }
        left[0] = left[1];
        left[1] = left[2];
        left[2] = left[3];
        right[0] = right[1];
        right[1] = right[2];
        right[2] = right[3];
        GET_EDGES(left[3], right[3])
        at -= 2;
        if (at < 0)
            at = parts * 2;
    }
}

#undef vectors
#undef GET_EDGES

/* Called in each field in which the effect moves. */
void PolylineParticle::step(const Emitter *, f32)
{
    if ((s32)places != 0)
        stepped = 1;
}
