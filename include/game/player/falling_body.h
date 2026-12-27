#ifndef GAME_PLAYER_FALLING_BODY_H
#define GAME_PLAYER_FALLING_BODY_H

/*
 * FallingBody: a thing that is thrown or knocked away, such as a gadget that the player loses. It flies in an arc, bounces a few
 * times, rolls and comes to rest. Its shape is a few spheres. The name is ours.
 */

#include <bits/c++config.h>
#define __USE_MALLOC 1          /* the vector takes its memory from malloc, as in the original */
#include <vector>
#include "game/gadgets/gadget.h"
#include "game/gadgets/vector.h"
#include "game/player/mover.h"
#include "game/player/turning.h"

extern "C" void ClearedPointTween_construct(PointTween *);    /* sets everything to 0 */

/* A part of the shape. */
struct BodySphere {
    WorldPoint center;          /* in the body; w is 1 */
    WorldPoint place;           /* 0x10: in the world, one frame ago */
    f32 radius;                 /* 0x20 */
} __attribute__((aligned(16)));

struct FallingPath : PointTween {
    FallingPath() { ClearedPointTween_construct(this); }
};

/* A point, moved by a matrix. */
static inline Vector placeIn(Vector x, Vector y, Vector z, Vector position, Vector point)
{
    Vector sum, result;
    sum = __builtin_mips5900_vmulbc(15, x, point, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, y, point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, z, point, 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, position, point, 8, result);
    return result;
}
struct FallingBodyData {
    std::vector<BodySphere> spheres;
    TurnMatrix matrix;            /* 0x10 */
    FallingPath path;           /* 0x50 */
    u128 pivot;                 /* 0xB0: the point in the body around which it turns */
    u128 axis;                  /* 0xC0: it turns around this axis, */
    f32 turn;                   /* 0xD0: by this angle in each frame */
    f32 weight;                 /* 0xD4: at 2 the ground turns the body half as much as at 1 */
    f32 rightTurns;
    bool resting;               /* 0xDC: it lies still */

    inline FallingBodyData() NOT_INLINED;
    /* The middle of a sphere in the world. */
    Vector placeOf(const BodySphere *sphere) const
    {
        return placeIn((Vector)matrix.x, (Vector)matrix.y, (Vector)matrix.z, (Vector)matrix.position, (Vector)sphere->center.position);
    }
    void move();
    void makeMatrix();
    void touchGround();
};                              /* 0xE0 */

/* What the owner has: only a pointer. */
struct FallingBody {
    FallingBodyData *data;

    FallingBody();
    ~FallingBody();
    void clearSpheres();
    void addSphere(u128 center, f32 radius);
    PointTween *getPath();
    void shift(u128 way);
    void FallingBody_setWeight(f32 weight);
    void setTurn(u128 axis, f32 angle);
    void turnAtRandom(f32 angle);
    void FallingBody_setRightTurns(f32 value);
    void setPivot(u128 point);
    void getMatrix(AxisMatrix *out);
    void throwTo(Vector from, Vector to, f32 seconds, f32 height, f32 probe);
    void update();
};

#endif
