#ifndef GAME_ENEMIES_NAVIGATION_WALKERS_H
#define GAME_ENEMIES_NAVIGATION_WALKERS_H

/*
 * How the enemies stay on the ground that is made for them. The ways of a stage are a mesh of triangles (class NavGraph,
 * for the enemies the file nav_enemy.nav); each triangle knows its neighbors. A walker remembers the triangle that it stands
 * on. The enemy moves freely first, then it asks its walker where that movement ends: at the wanted point, or at the edge of
 * the mesh.
 *
 * Only x and z count for the mesh. The height comes from the caller.
 *
 * There are three kinds, each with functions for the same purposes:
 *   NavWalker  the default enemies (zak_gnd_...). Keeps a distance to the edges and knows the walls of the neighbors too.
 *   NavMover   most other enemies.
 *   NavFlyer   the flying enemies (zak_sky_...). Does not slide along an edge: it stops and its listener decides.
 *
 * A wall is an upright plane on an edge of a triangle: its normal in x, y, z points into the triangle, w is the distance of
 * the origin; a point outside has a negative distance from it. Wall i stands on the edge from corner i to corner i + 1.
 * A set of walls has bit i for wall i.
 */

#include "game/types.h"

struct NavTriangle;             /* a triangle of the mesh; owned by collision/nav_graph */
struct NavWalker;
struct NavMover;
struct NavFlyer;

/* ---- NavWalker ---- */

struct NavWalkerListener {
    /* The set of walls that the wanted place lies behind has changed, or the way there is blocked (NavWalker_move). */
    virtual s32 onWalls(NavWalker *walker, const simd::Vector *wanted, simd::Vector *place, s32 walls);
    /* Only from NavWalker_moveStraight: the way leaves the triangle at `place`. The answer decides, see there. */
    virtual s32 onCross(NavWalker *walker, const simd::Vector *wanted, simd::Vector *place, s32);
};

/* The walls of one triangle. */
struct NavWalls {
    NavWalls();                 /* sets the planes to 0 */

    simd::Vector planes[3];
    s32 neighbors[3];           /* 0x30: which neighbor of the triangle is behind each wall; -1: none, or a closed one */
};

/* sizeof is 0x40. */

/* A point. matching device: the empty constructor leaves an empty loop in the constructor of NavWalker. */
struct NavPoint : simd::Vector {
    NavPoint() {}
};

struct NavWalker {
    NavWalker() throw();        /* on no triangle: NavWalker_start puts it on one */
    NavWalker(NavTriangle *triangle, const simd::Vector *position, f32 margin);

    simd::Vector position;      /* 0x000 */
    NavWalls walls;             /* 0x010: of its triangle, moved inward by margin */
    NavWalls neighborWalls[3];  /* 0x050: the same for each neighbor, in the order of the mesh */
    NavPoint corners[3];        /* 0x110: where the walls i and i + 1 meet; height 0 */
    NavTriangle *triangle;      /* 0x140: 0: not on the mesh, then nothing holds it back */
    f32 margin;                 /* 0x144: distance to keep from the edges */
    s32 behindWalls;            /* 0x148: the walls that the last wanted place was behind */
    NavWalkerListener *listener; /* 0x14C */
};

/* sizeof is 0x150. */

/* ---- NavMover and NavFlyer ---- */

struct NavMoverListener {
    /* The wanted place is behind this wall, and there is no neighbor. Called once, until the way is free again. */
    virtual void onBlocked(NavMover *mover, const simd::Vector *wanted, s32 wall);
};

struct NavFlyerListener {
    /* The way ends at the edge of the mesh. count: how many walls the wanted place is behind; wall: a set with the last one
     * of them, or 0. */
    virtual void onBlocked(NavFlyer *flyer, const simd::Vector *wanted, s32 count, s32 wall);
};

/* What the two have in common. */
struct NavBody {
    simd::Vector position;      /* 0x00 */
    NavTriangle *triangle;      /* 0x10: 0: not on the mesh, then nothing holds it back */
    simd::Vector planes[3];     /* 0x20: the walls of the triangle */
    s32 neighbors[3];           /* 0x50: as in NavWalls */
    b8 blocked;                 /* 0x5C: the listener knows that the way is blocked */
};

struct NavMover : NavBody {
    NavMoverListener *listener; /* 0x60: may be 0 */
};

struct NavFlyer : NavBody {
    NavFlyerListener *listener; /* 0x60: may be 0 */
};

/* sizeof is 0x70. */

extern "C" {
/* The plane through three points: unit normal, distance of the origin in w. */
void nav_makePlane(simd::Vector *plane, const simd::Vector *a, const simd::Vector *b, const simd::Vector *c);
simd::Vector nav_intersectWalls(const simd::Vector *first, const simd::Vector *second);
void nav_drawPlane(const simd::Vector *plane, const simd::Vector *position, const simd::Vector &color, u8 drawMode, f32 size);

/* The two copies of the constructor. */
void NavWalker_construct_base(NavWalker *self, NavTriangle *triangle, const simd::Vector *position, f32 margin);
void NavWalker_construct(NavWalker *self, NavTriangle *triangle, const simd::Vector *position, f32 margin);
void NavWalker_start(NavWalker *self, NavTriangle *triangle, const simd::Vector *position, f32 margin);
s32 NavWalker_isInside(const NavWalker *self, simd::Vector point);
simd::Vector NavWalker_limit(const NavWalker *self, simd::Vector point);
void NavWalker_makeWalls(const NavWalker *self, NavWalls *walls, NavTriangle *triangle);
void NavWalker_updateWalls(NavWalker *self);
s32 NavWalker_testWalls(const NavWalker *self, const simd::Vector *point, const NavWalls *walls, s32 *passages);
s32 NavWalker_findWalls(const NavWalker *self, const simd::Vector *point);
simd::Vector NavWalker_move(NavWalker *self, const simd::Vector *wanted);
void NavWalker_moveStraight(NavWalker *self, const simd::Vector *wanted);
void NavWalker_draw(const NavWalker *self);

void NavMover_start(NavMover *self, NavTriangle *triangle, const simd::Vector *position);
void NavMover_updateWalls(NavMover *self);
simd::Vector NavMover_move(NavMover *self, const simd::Vector *wanted, bool commit);
simd::Vector NavMover_limit(const NavMover *self, simd::Vector point);
void NavMover_draw(const NavMover *self);

void NavFlyer_start(NavFlyer *self, NavTriangle *triangle, const simd::Vector *position);
void NavFlyer_updateWalls(NavFlyer *self);
simd::Vector NavFlyer_move(NavFlyer *self, const simd::Vector *wanted);
simd::Vector NavFlyer_limit(const NavFlyer *self, simd::Vector point);

/* The straight way from start to end over the triangles, as far as they reach. last: gets the triangle that was reached. */
simd::Vector navTriangle_followLine(NavTriangle *self, simd::Vector start, simd::Vector end, NavTriangle **last);
}

#endif
