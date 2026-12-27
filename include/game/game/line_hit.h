#ifndef GAME_GAME_LINE_HIT_H
#define GAME_GAME_LINE_HIT_H

/*
 * Asking for walls, floors and objects with ground on them: what does a line hit first (LineHit), what is near a point
 * (NearWalls). The questions go to the only collision world, collisionWorld, which every scene with a stage makes when it begins
 * and deletes at its end. Objects that move enter themselves into it in each frame.
 */

#include "game/types.h"

#ifdef __cplusplus

struct Entity;

/*
 * What a line from one point to another hits first. The constructors ask at once; the object is the answer.
 *
 *   ignored    an object that is not hit, usually the one that asks; or 0
 *   kind       0 to 7: for whom the walls count. A wall has a bit for each kind (0 is what most callers take).
 *   unknown    handed on; almost always 0
 *   radius     the line is as thick as a ball of this radius
 */
struct LineHit {
    u128 point, normal;
    Entity *object;                 /* 0x20: the object to which the wall belongs, or 0 for the stage */
    s32 unknown_24;
    s32 surface;                    /* 0x28: number of the polygon, for getWallAttribute, which tells what it is made of */
    s8 found;                       /* 0x2C: 1 if something was hit. Otherwise the other fields say nothing. */

    LineHit() {}
    LineHit(u128 from, u128 to, s32 ignored, s32 kind, u8 unknown);
    LineHit(u128 from, u128 to, s32 ignored, s32 kind, u8 unknown, f32 radius);
    LineHit(u128 from, u128 to, f32 radius, s32 ignored, s32 kind, u8 unknown); /* a radius of 0 or less is a thin line */
};                                  /* 0x30 */

/* The polygons that a ball touches. Whoever makes one deletes the list (delete[]). */
struct NearWalls {
    void *polygons;                 /* 0x40 bytes each: three corners and probably the normal */
    s32 count;

    NearWalls(u128 center, s32 ignored, s32 kind, u8 unknown, f32 radius);
};

struct Corner {
    u128 quad;

    Corner() {}
};

/* The polygon that a line goes through, if it is exactly one. Nobody makes one. */
struct SinglePolygon {
    Corner corners[3];
    u128 normal;                    /* 0x30: probably */
    bool found;                     /* 0x40 */

    SinglePolygon(u128 from, u128 to, void *ignored, s32 kind, u8 unknown);
};

extern "C" {
/* The constructor LineHit(from, to, ignored, kind, unknown) under its plain name. */
void LineHit_construct(LineHit *self, u128 from, u128 to, s32 ignored, s32 kind, s32 unknown);

void collisionWorld_create(bool large);   /* room for 256 moving objects in Mesal Gear Solid (large), otherwise for 128 */
void collisionWorld_delete();
void collisionWorld_clear();            /* once per frame: forgets the moving objects */
/* Adds the walls of an object at this place for the frame. */
void collisionWorld_add(const void *matrix, const void *shape, s32 object);
}

#endif

#endif
