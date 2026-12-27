#ifndef GAME_COLLISION_STAGE_WALLS_H
#define GAME_COLLISION_STAGE_WALLS_H

/*
 * The walls and floors of the stage, and the searches in them that nearly everything in the game uses: what does a line hit,
 * what does a moving sphere hit, which triangles lie around a point.
 *
 *     WallHit ground(above, below, self, WALL_FOR_OBJECT, false);
 *     if (ground.found)
 *         position = ground.point;
 *
 * The detector collisionWorld holds one MeshPrim for each piece of the stage; the objects that carry walls enter them again in
 * every frame (collisionWorld_add). It exists as long as a stage does.
 */

#include "game/collision/collision_detector.h"

/*
 * The first wall on the way from start to end; the constructor searches. ignore: walls that were entered for this object do
 * not count, 0: all count. user: who asks (WallUser); a wall can let some of them pass. twoSided: triangles that are seen
 * from behind count too.
 */
struct WallHit {
    simd::Vector point;         /* w: the part of the way up to it, 0 to 1 */
    simd::Vector normal;        /* 0x10: points out of the wall, its length is 1 */
    void *object;               /* 0x20: the object that entered the wall; 0 for the stage itself */
    s32 shape;                  /* 0x24: the number that this object gave it: always 0 for walls */
    s32 attribute;              /* 0x28: row of wallattr.exdb, see getWallAttribute */
    s8 found;                   /* 0x2C: true or false; without a hit the other fields are not set */

    /* a line, or with a radius above 0 a sphere */
    WallHit(u128 start, u128 end, f32 radius, void *ignore, s32 user, u8 twoSided);
    /* a line */
    WallHit(u128 start, u128 end, void *ignore, s32 user, u8 twoSided);
    /* a sphere */
    WallHit(u128 start, u128 end, void *ignore, s32 user, u8 twoSided, f32 radius);
};

/* All triangles that touch a sphere. ignore is not looked at: walls of the object itself count too. */
struct WallContacts {
    FoundTriangle *entries;
    s32 count;

    WallContacts(u128 center, void *ignore, s32 user, u8 twoSided, f32 radius);
};

/* The first triangle on a line, with its corners. Nothing in the game uses it. */
struct WallTriangle {
    CornerPoint corner[3];
    simd::Vector normal;        /* 0x30 */
    bool found;                 /* 0x40 */

    WallTriangle(u128 start, u128 end, void *ignore, s32 user, u8 twoSided);
};

/* What a wall is made of and does: a row of the table wallattr.exdb. 0x100 bytes. */
struct WallAttribute {
    u8 unknown_00[0x20];
    char flags[0xE0];           /* 0x20: Japanese characters, one for each WallFlag; where the text ends is not known */
};

/* The flags of a WallAttribute as bits. The characters in the table mean cliff, fall down, slippery, ninja. */
enum WallFlag {
    WALL_CLIFF = 1,
    WALL_FALL_DOWN = 2,
    WALL_SLIPPERY = 4,
    WALL_NINJA = 8              /* the ninja costume can run along it */
};

/* How long the searches with a line take, for a debugging display. */
struct WallSearchTimes {
    s32 average;                /* of the last 100 searches, in ticks of GetTimerSystemTime */
    s64 total;                  /* 0x08 */
    s32 samples;                /* 0x10: up to 100, then the average is made */
    s32 searches;               /* 0x14: since the last collisionWorld_clear */
    s64 start;                  /* 0x18 */
};

extern "C" {
extern CollisionDetector *collisionWorld;
extern WallSearchTimes lineHitProfile;

void collisionWorld_create(u8 large);           /* 256 pieces, or 128 */
void collisionWorld_delete();
/* In every frame: clear, add for each piece, build; then searches are possible. */
void collisionWorld_clear();
void collisionWorld_add(const Matrix *place, const CollisionBody *body, void *object);
void stageWalls_build();
void stageWalls_draw();                     /* for debugging, if it is switched on */
const char *stageWalls_getTimesText();

const WallAttribute *getWallAttribute(s32 row); /* of the table of the present stage */
s32 WallHit_getFlags(const WallHit *self);      /* WallFlag bits */
s32 WallContacts_getFlags(const WallContacts *self, s32 index);
}

#endif
