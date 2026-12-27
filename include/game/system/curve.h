#ifndef GAME_SYSTEM_CURVE_H
#define GAME_SYSTEM_CURVE_H

#include "game/types.h"

/* Two matrices that turn the powers of the position, (p^3, p^2, p, 1), into weights: of the points for the place on the curve, of
 * the differences between them for the tangent. */
struct CurveMatrices {
    simd::Vector point[4];      /* 0x00 */
    simd::Vector tangent[4];    /* 0x40 */
};

enum CurveKind {
    CURVE_FOUR_POINTS = 1,      /* cubic; otherwise three points, quadratic */
    CURVE_FLAT = 2              /* a flatter curve: its tangents at the ends are the first and the last difference. Without this
                                 * bit it is a Bezier curve, where they are two (three points) or three times (four) as long */
};

/* What has been calculated for the present position. */
enum CurveKnown {
    CURVE_KNOWS_POINT = 1,
    CURVE_KNOWS_TANGENT = 2
};

/*
 * A path through the air: begins in the first point, ends in the last one, and is pulled towards the points between them.
 * Missiles and other weapons of the bosses, some moving characters and a camera follow such curves. The object holds one position on
 * the curve, 0.0 for its begin to 1.0 for its end, which moves on by a distance.
 */
struct Curve {
    simd::Vector points[4];         /* 0x00: the fourth is 0 for a curve with three points */
    simd::Vector differences[4];    /* 0x40: from each point to the next one */
    simd::Vector point;             /* 0x80: the place at the position, if `known` says so */
    simd::Vector tangent;           /* 0x90: the direction there; its length is the distance for a step of 1.0 */
    CurveMatrices *matrices;        /* 0xA0: those of its kind */
    f32 position;                   /* 0xA4: 0.0 to 1.0 */
    s32 known;                      /* 0xA8: CurveKnown */
    s32 kind;                       /* 0xAC: CurveKind */
};

/* sizeof is 0xB0. */

extern "C" {
/* Makes a curve and puts the position at its begin. A middle point less than 1 unit away from a neighbour does not count: four points
 * become three, and three points become a straight line (only if the middle one is too near to the start). If the start and the end of
 * three points are less than 1 unit apart, the position is at the end at once. */
void Curve_setThreePoints(Curve *self, u128 start, u128 middle, u128 end, s32 flat);
void Curve_setFourPoints(Curve *self, u128 start, u128 second, u128 third, u128 end, s32 flat);

/* The place and the direction at the position. They are kept in the object: ask `known` before calling. */
simd::Floats Curve_calculatePoint(Curve *self);
simd::Floats Curve_calculateTangent(Curve *self);

/* Moves the position by a distance along the curve, also backwards. Returns 1 at the end. Backwards it can go beyond the begin; the
 * next call from there does nothing and returns 1. */
s32 Curve_move(Curve *self, f32 distance);
/* Moves the position forward; returns the part of the distance that goes beyond the end of the curve. */
f32 Curve_moveForward(Curve *self, f32 distance);

/* Draws the lines between the points in red and the curve in green, with the debug lines. */
void Curve_drawDebug(Curve *self);
/* A test of the curves with the first controller. Nothing calls it. */
void curveTest_update();
}

#endif
