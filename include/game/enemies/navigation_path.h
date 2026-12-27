#ifndef GAME_ENEMIES_NAVIGATION_PATH_H
#define GAME_ENEMIES_NAVIGATION_PATH_H

/*
 * A smooth way through a row of points, as the flying producer of enemies `zak_gen_sky` flies it, and two small helpers:
 * numbers drawn by lot, and the words of a line of settings.
 */

#include "game/types.h"

struct CurvePath;

/* Where a CurvePath gets its points. The one of `zak_gen_sky` (table 0x006AB5B0) goes along the nodes of a way of the stage. */
struct CurvePathSource {
    virtual void start(CurvePath *path);                /* 0x00: goes to the first point */
    virtual simd::Vector getPoint(CurvePath *path);     /* 0x04: the present point */
    virtual s32 next(CurvePath *path);                  /* 0x08: goes to the next one; 0: there is none */
    virtual s32 save(CurvePath *path);                  /* 0x0C: remembers where it is, for a trial */
    virtual s32 restore(CurvePath *path);               /* 0x10: goes back there */
    virtual void finish(CurvePath *path);               /* 0x14: the path is at its end */
};

/* A curve that runs through all of its points (Catmull-Rom). It runs piece by piece, each from points[1] to points[2]. */
struct CurvePath {
    simd::Vector position;      /* 0x00: the present place on the curve */
    simd::Vector points[4];     /* 0x10: the ends of the piece and the points before and after them */
    simd::Vector unknown_50;    /* 0x50: not used here; `zak_gen_sky` takes it for the direction of its model */
    f32 progress;               /* 0x60: 0 at the beginning of the piece, 1 at its end */
    f32 length;                 /* 0x64: length of the piece, for all but the first from the progress at its beginning on */
    CurvePathSource *source;    /* 0x68 */
    b8 last;                    /* 0x6C: this is the last piece */
};

/* sizeof is 0x70. */

/* A list of numbers from which each is drawn once. */
struct IndexPool {
    s32 *numbers;               /* a drawn one becomes -1 */
    s32 count;
    s32 left;                   /* how many are not drawn yet */
};

extern "C" {
s32 IndexPool_take(IndexPool *self);

simd::Vector curve_interpolate(const simd::Vector *before, const simd::Vector *start, const simd::Vector *end,
                               const simd::Vector *after, f32 progress);
f32 CurvePath_measure(const CurvePath *self, f32 progress);
s32 CurvePath_start(CurvePath *self);
s32 CurvePath_advance(CurvePath *self, f32 step);
s32 CurvePath_moveBy(CurvePath *self, f32 distance);

s32 enemy_splitWords(char *line, char **words, s32 most);
}

#endif
