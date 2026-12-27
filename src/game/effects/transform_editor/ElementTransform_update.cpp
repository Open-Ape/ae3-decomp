/* A function of transform_editor.cpp in a file of its own: it does not match next to the others yet. */
#include "game/effects/emitter.h"

extern "C" {
f32 simd_getX(u128);    /* the x of a vector; the y is simd_getY */
f32 simd_getZ(u128);    /* the z; the w is Vector_getW */
f32 fastSin(f32);           /* sine and cosine of an angle in radians */
f32 fastCos(f32);
}

/* The w of a vector, in place. */
static inline f32 getW(u128 v)
{
    return getX((u128)__builtin_mips5900_prot3w((VecWords)__builtin_mips5900_pcpyud((VecPairs)v, (VecPairs)(s128)0)));
}

/* The value of a course at this time: each lane with its own curve. x is calculated by the caller. */
static inline u128 valueWithX(const VectorCourse &course, f32 time, f32 x)
{
    f32 changeY = simd_getY(course.change.quad);
    f32 y = EffectCurve_evaluate(&course.curves->lane[1], time, simd_getY(course.start.quad), changeY);
    f32 changeZ = simd_getZ(course.change.quad);
    f32 z = EffectCurve_evaluate(&course.curves->lane[2], time, simd_getZ(course.start.quad), changeZ);
    f32 changeW = Vector_getW(course.change.quad);
    f32 w = EffectCurve_evaluate(&course.curves->lane[3], time, Vector_getW(course.start.quad), changeW);
    return simd_Vector_make(x, y, z, w);
}

/* The same with the start taken apart in place. */
static inline u128 positionAt(const VectorCourse &course, f32 time)
{
    f32 x = evaluate(&course.curves->lane[0], time, getX(course.start.quad), simd_getX(course.change.quad));
    f32 changeY = simd_getY(course.change.quad);
    f32 y = EffectCurve_evaluate(&course.curves->lane[1], time, getY(course.start.quad), changeY);
    f32 changeZ = simd_getZ(course.change.quad);
    f32 z = EffectCurve_evaluate(&course.curves->lane[2], time, getZ(course.start.quad), changeZ);
    f32 changeW = Vector_getW(course.change.quad);
    f32 w = EffectCurve_evaluate(&course.curves->lane[3], time, getW(course.start.quad), changeW);
    return simd_Vector_make(x, y, z, w);
}

/* Four rows without a constructor. */
struct Rows {
    simd::Vector row[4];
};

/* Turns around the three axes, by an angle in radians. */
static inline void setTurnX(Rows &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f),
         z = simd_Vector_make(0.0f, -s, c, 0.0f), position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = position;
}

static inline void setTurnY(Rows &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(s, 0.0f, c, 0.0f), position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = position;
}

static inline void setTurnZ(Rows &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f),
         z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = position;
}

static inline void multiply(Rows &out, const Rows &a, const Rows &b)
{
    Matrix_construct(&out);
    Matrix_multiply((Matrix *)&out, (const Matrix *)&a, (const Matrix *)&b);
}

static inline void setPlacement(EffectPlacement *out, const Rows &m, Vec scale)
{
    u128 x = m.row[0].quad, y = m.row[1].quad, z = m.row[2].quad, position = m.row[3].quad;
    out->matrix.row[0].quad = x;
    out->matrix.row[1].quad = y;
    out->matrix.row[2].quad = z;
    out->matrix.row[3].quad = simd_withW(position, 1.0f);
    out->scale = scale;
}

/* Called in each field for an emitter at work: sets the placement for this time of its life (0 to 1). The emitter is turned
 * about z first in the axes that the turns about y and x have made. */
extern "C" void ElementTransform_update(ElementTransform *self, f32 time)
{
    Rows x, y, z, m, xy;
    /* matching device: arrays of one element keep the four vectors in memory. */
    u128 position[1], angle[1], size[1], origin[1];
    u128 value = positionAt(self->position, time);
    position[0] = value;

    /* The position with 1 as w. */
    VecWords low;
    /* matching device: packs the 1 beside the z of the vector. */
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(1.0f), "r"(value));
    /* matching device: fixed register for the upper half. */
    register VecPairs high asm("$15") = (VecPairs)__builtin_mips5900_prot3w(low);
    u128 point = (u128)__builtin_mips5900_pcpyld(high, (VecPairs)value);
    /* matching device: no code. The angle is read after the new vector is complete, and t7 stays taken. */
    asm("" : "+m"(self->angle.start.quad), "+m"(self->angle.change.quad) : "r"(point) : "$15");
    const EffectCurves *curves = self->angle.curves;
    /* matching device: fixed register for the start. */
    register u128 start asm("$13") = self->angle.start.quad;
    u128 change = self->angle.change.quad;
    /* matching device: no code. The new vector is stored after the start is read. */
    asm("" : "=r"(point) : "0"(point), "r"(start), "m"(position[0]));
    origin[0] = point;
    f32 startX = getX(start);
    angle[0] = valueWithX(self->angle, time, evaluate(&curves->lane[0], time, startX, simd_getX(change)));

    /* matching device: the result and the placement are reached through pointers. */
    Rows *result = &m;
    EffectPlacement *out = &self->placement;
    Vec turns = (Vec)makeVec(6.2831855f, 6.2831855f, 6.2831855f, 0.0f);     /* 2 pi */
    u128 radians = (u128)__builtin_mips5900_vmul(15, *(Vec *)&angle[0], turns, turns);
    f32 angleX = getX(radians);
    Matrix_construct(&x);
    setTurnX(x, angleX);
    Matrix_construct(&y);
    setTurnY(y, getY(radians));
    Matrix_construct(&z);
    setTurnZ(z, getZ(radians));
    multiply(xy, x, y);
    multiply(*result, z, xy);
    result->row[3].quad = origin[0];
    size[0] = valueWithX(self->scale, time,
                         evaluate(&self->scale.curves->lane[0], time, getX(self->scale.start.quad),
                                  simd_getX(self->scale.change.quad)));
    setPlacement(out, *result, (Vec)size[0]);
}
