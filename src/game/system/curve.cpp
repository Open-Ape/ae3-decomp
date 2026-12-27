/*
 * Curves with three or four points (see the header). A place on a curve is a sum of the points, and each point has a weight that
 * is a polynomial of the position. The tangent is the same with the differences between the points.
 */
#include "game/system/curve.h"
#include "game/system/curve_math.h"

/* matching device: reserve vf0, the constant (0, 0, 0, 1), for the whole file. */
register Floats unit asm("vf0");

/* A distance is walked in steps of the position not larger than this; in each step the length of the tangent tells how far it is. */
#define STEP 0.125f

extern "C" {
/* One pair for each kind of curve (CurveKind). */
extern CurveMatrices curve_matrices[4];
/* Sets the four rows of a matrix. */
void Matrix_setRows(simd::Vector *matrix, u128 x, u128 y, u128 z, u128 w);
}

static inline Floats middleOf(Floats a, Floats b)
{
    f32 half = 0.5f;
    Floats x = scale(a, half);
    /* matching device: scale the second point after the first. */
    asm("" : "+j"(half) : "j"(x));
    Floats y = scale(b, half);
    return add(x, y);
}

/* The sum of four vectors with four weights. */
static inline Floats weigh(const simd::Vector &a, const simd::Vector &b, const simd::Vector &c, const simd::Vector &d, Floats weights)
{
    Floats sum = __builtin_mips5900_vmulbc(15, a, weights, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, b, weights, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, c, weights, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, d, weights, 8, sum);
}

/* A place or a tangent: the powers of the position give the weights, and these the sum of the vectors v. */
#define ON_CURVE(v, matrix, powers)     weigh(v[0], v[1], v[2], v[3], weigh(matrix[0], matrix[1], matrix[2], matrix[3], powers))

extern "C" {

void Curve_setThreePoints(Curve *self, u128 start, u128 middle, u128 end, s32 flat)
{
    u128 pull = middle;
    /* matching device: the copy in another vector type gives the end point its second VU register. */
    Words last = (Words)end;
    f32 toMiddle = lengthSquared(subtract((Floats)pull, (Floats)start));
    f32 toEnd = lengthSquared(subtract((Floats)last, (Floats)start));

    if (toMiddle < 1.0f)
        pull = bits(middleOf((Floats)start, (Floats)end));
    Floats zero = makeVector(0.0f, 0.0f, 0.0f, 0.0f);
    s32 kind = flat ? CURVE_FLAT : 0;
    self->kind = kind;
    self->matrices = &curve_matrices[kind];
    self->known = 0;
    self->position = 0.0f;
    self->points[0] = start;
    self->differences[0] = subtract((Floats)pull, (Floats)start);
    self->points[1] = pull;
    self->differences[1] = subtract((Floats)last, (Floats)pull);
    self->points[2] = end;
    self->differences[2] = subtract(zero, (Floats)last);
    self->points[3] = bits(zero);
    self->differences[3] = zero;
    if (toEnd < 1.0f)
        self->position = 1.0f;      /* a curve without a length is at its end already */
}

Floats Curve_calculatePoint(Curve *self)
{
    f32 p = self->position;
    f32 square = p * p;
    Floats powers = makeVector(square * p, square, p, 1.0f);
    Floats value = ON_CURVE(self->points, self->matrices->point, powers);
    self->known |= CURVE_KNOWS_POINT;
    self->point = value;
    return value;
}

Floats Curve_calculateTangent(Curve *self)
{
    f32 p = self->position;
    f32 square = p * p;
    Floats powers = makeVector(square * p, square, p, 1.0f);
    Floats value = ON_CURVE(self->differences, self->matrices->tangent, powers);
    self->known |= CURVE_KNOWS_TANGENT;
    self->tangent = value;
    return value;
}

static inline f32 lengthOf(Floats v)
{
    return __builtin_sqrtf(lengthSquared(v));
}

/* Adds a part of the curve to the position. Returns true at the end. */
static inline u8 advance(Curve *self, f32 part)
{
    self->known = 0;
    self->position += part;
    if (self->position >= 1.0f) {
        self->position = 1.0f;
        return true;
    }
    return false;
}

s32 Curve_move(Curve *self, f32 distance)
{
    if ((self->position <= 0.0f && distance < 0.0f) || (self->position >= 1.0f && distance > 0.0f))
        return true;
    for (;;) {
        Floats tangent = (self->known & CURVE_KNOWS_TANGENT) ? (Floats)self->tangent.quad : Curve_calculateTangent(self);
        f32 length = lengthOf(tangent);
        f32 step = length * STEP;
        f32 size;
        /* matching device: the absolute value of the distance, taken after the length of the step. */
        asm("abs.s %0,%1" : "=f"(size) : "f"(distance));
        if (!(size <= step)) {
            if (distance < 0.0f) {
                if (advance(self, -STEP))
                    return true;
                distance += step;
            } else {
                if (advance(self, STEP))
                    return true;
                distance -= step;
            }
        } else {
            /* matching device: the last step gets its own copy of the limit 1.0. */
            asm("");
            return advance(self, distance / length);
        }
    }
}

f32 Curve_moveForward(Curve *self, f32 distance)
{
    if (self->position >= 1.0f)
        return distance;
    while (distance > 0.0f) {
        Floats tangent = (self->known & CURVE_KNOWS_TANGENT) ? (Floats)self->tangent.quad : Curve_calculateTangent(self);
        f32 length = lengthOf(tangent);
        f32 step = length * STEP;
        f32 next;
        if (distance <= step) {
            next = self->position + distance / length;
            distance = 0.0f;
        } else {
            distance -= step;
            next = self->position + STEP;
        }
        if (next >= 1.0f) {
            self->known = 0;
            self->position = 1.0f;
            return distance + (next - 1.0f) * length;
        }
        self->position = next;
        self->known = 0;
    }
    return 0.0f;
}

/* matching device: pack the numbers in pairs without a way through the memory. */
static inline u128 row(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* The constructor of curve_matrices. Each row is the weights that belong to one power of the position: first p^3, last 1. */
void curve_initGlobals(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        Matrix_setRows(curve_matrices[0].point, row(0.0f, 0.0f, 0.0f, 0.0f), row(1.0f, -2.0f, 1.0f, 0.0f),
                      row(-2.0f, 2.0f, 0.0f, 0.0f), row(1.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[0].tangent, row(0.0f, 0.0f, 0.0f, 0.0f), row(0.0f, 0.0f, 0.0f, 0.0f),
                      row(-2.0f, 2.0f, 0.0f, 0.0f), row(2.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[CURVE_FOUR_POINTS].point, row(-1.0f, 3.0f, -3.0f, 1.0f), row(3.0f, -6.0f, 3.0f, 0.0f),
                      row(-3.0f, 3.0f, 0.0f, 0.0f), row(1.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[CURVE_FOUR_POINTS].tangent, row(0.0f, 0.0f, 0.0f, 0.0f), row(3.0f, -6.0f, 3.0f, 0.0f),
                      row(-6.0f, 6.0f, 0.0f, 0.0f), row(3.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[CURVE_FLAT].point, row(1.0f, 0.0f, -1.0f, 0.0f), row(-1.0f, -1.0f, 2.0f, 0.0f),
                      row(-1.0f, 1.0f, 0.0f, 0.0f), row(1.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[CURVE_FLAT].tangent, row(0.0f, 0.0f, 0.0f, 0.0f), row(-3.0f, -3.0f, 0.0f, 0.0f),
                      row(2.0f, 4.0f, 0.0f, 0.0f), row(1.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[CURVE_FLAT | CURVE_FOUR_POINTS].point, row(1.0f, 1.0f, -1.0f, -1.0f),
                      row(-1.0f, -2.0f, 1.0f, 2.0f), row(-1.0f, 1.0f, 0.0f, 0.0f), row(1.0f, 0.0f, 0.0f, 0.0f));
        Matrix_setRows(curve_matrices[CURVE_FLAT | CURVE_FOUR_POINTS].tangent, row(0.0f, 0.0f, 0.0f, 0.0f),
                      row(-3.0f, -6.0f, -3.0f, 0.0f), row(2.0f, 6.0f, 4.0f, 0.0f), row(1.0f, 0.0f, 0.0f, 0.0f));
        /* matching device: a store that nobody reads keeps the last call a call. */
        construct = 0;
    }
}

void curve_construct()
{
    curve_initGlobals(1, 0xFFFF);
}
}
