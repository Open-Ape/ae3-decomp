#ifndef GAME_MONKEYS_WALK_H
#define GAME_MONKEYS_WALK_H

#include "game/monkeys/world.h"

namespace monkey {

/* A way over the mesh: the triangles from the present one to the last, found by AreaPath_construct (0x14 bytes). */
struct Route {
    u16 ***triangles;
    s32 count;
    u8 pad08[0x14 - 0x08];

    Route(u16 **const &triangle, u128 from, s32 key, u128 goal, s32 approaches, f32 distance);
    ~Route();
};

/*
 * A way that a monkey walks or runs, one stretch at a time: from the triangle on which it stands to a point in the farthest
 * triangle of the route that it can reach in a straight line. It goes round the corner in a curve, or it stops, turns and goes
 * straight on. The process ends at the end of the stretch: DONE at the goal, else STOPPED, and whoever wants to go on
 * makes a new route.
 */
struct WalkProcess : StepProcess<WalkProcess> {
    Task task;                  /* 0x10 */
    Route *route;               /* 0x18 */
    bool leavesTriangle;        /* 0x1C: the route has more than one triangle */
    u8 runs;                    /* 0x1D */
    simd::Vector goal;          /* 0x20: where it wants to be in the end, */
    bool hasGoal;               /* 0x30: if it wants to be at a certain place */
    simd::Vector target;        /* 0x40: the end of this stretch */
    u16 **triangle;             /* 0x50: the triangle of the target; 0 after the monkey has got there */
    simd::Vector corner;        /* 0x60: the middle of the curve */

    WalkProcess(Body *body, Route *route, s32 runs);
    WalkProcess(Body *body, Route *route, simd::Vector goal, s32 runs);
    virtual s32 onHit(Entity *source, const Hit *hit);
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32 gadget, Parry *undecided) { return task.startParry(gadget, undecided); }
    virtual s32 update(StopWish stop);

    void chooseStep();
    void chooseTarget(u128 from);
    simd::Vector choosePoint(u16 **triangle);
    bool isThere();
    bool hasGapAhead();
    bool isAtGoal();

    s32 followCurve(StopWish stop);
    s32 brake(StopWish stop);
    s32 turn(StopWish stop);
    s32 goStraight(StopWish stop);
    s32 jumpAcross(StopWish stop);
};

/* A number between 0 and 1 as the weight of a corner: 1/15 to 13/15, so that no point lies at the edge of a triangle. */
static inline f32 cornerWeight(f32 share) { return share * 0.8f + 0.06666666f; }

/* A random point in a triangle, not at its edge. The corners stay in the registers for 128-bit numbers. */
static inline simd::Vector randomPoint(u128 a, u128 b, u128 c)
{
    f32 first = Random_nextFloat(gameRandom);
    f32 rest = 1.0f - first;
    f32 second = Random_float(gameRandom, 0.0f, rest);
    f32 firstWeight = cornerWeight(first);
    f32 secondWeight = cornerWeight(second);
    simd::Vector x = scale((simd::Vector)a, firstWeight);
    simd::Vector y = scale((simd::Vector)b, secondWeight);
    f32 third = rest - second;
    third = third * 0.8f + 0.06666666f;
    simd::Vector z = scale((simd::Vector)c, third);
    return add(add(x, y), z);
}

/* The same with corners in the registers for vectors. */
static inline simd::Vector randomPointIn(simd::Vector a, simd::Vector b, simd::Vector c)
{
    f32 u = Random_nextFloat(gameRandom);
    f32 rest = 1.0f - u;
    f32 v = Random_float(gameRandom, 0.0f, rest);
    f32 w = rest - v;
    u *= 0.8f;
    v *= 0.8f;
    w = w * 0.8f + 0.0666666627f;
    return add(add(scale(a, u + 0.0666666627f), scale(b, v + 0.0666666627f)), scale(c, w));
}

/* Of six random points in a triangle the one that lies best on the way from one place to another. */
extern "C" simd::Vector monkey_choosePointBetween(u16 **triangle, simd::Vector from, simd::Vector to);

}

#endif
