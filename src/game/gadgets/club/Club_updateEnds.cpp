/* matching device: -fno-schedule-insns keeps the order in which the rows of the matrix are read. That is why this function of
 * club.cpp has a file of its own. */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/club.h"

/* The four steps of a point times a matrix. */
static inline u128 timesX(u128 row, u128 point)
{
    Vector a = (Vector)row, b = (Vector)point;
    return (u128)__builtin_mips5900_vmulbc(15, a, b, 1, a);
}

static inline u128 plusY(u128 sum, u128 row, u128 point)
{
    Vector a = (Vector)sum, b = (Vector)row;
    return (u128)__builtin_mips5900_vmaddbc(15, a, b, (Vector)point, 2, b);
}

static inline u128 plusZ(u128 sum, u128 row, u128 point)
{
    Vector a = (Vector)sum, b = (Vector)row;
    return (u128)__builtin_mips5900_vmaddbc(15, a, b, (Vector)point, 4, b);
}

static inline u128 plusPosition(u128 sum, u128 row)
{
    Vector a = (Vector)sum, b = (Vector)row;
    return (u128)__builtin_mips5900_vmaddbc(15, a, b, vf0, 8, b);
}

/* Notes where both ends of the club are in the world: for the hits and for the trail. */
void Club::updateEnds()
{
    Animator *animator = model->object->animator;
    s32 joints = (s32)Animator_getModelMtxArray(animator);
    s32 i = 0;
    WorldPoint *end = ends;
    u128 world[4];
    world[0] = animator->matrix.row[0];
    world[1] = animator->matrix.row[1];
    world[2] = animator->matrix.row[2];
    world[3] = animator->matrix.row[3];
    do {
        s32 offset = i * 4;
        Club *at = (Club *)(offset + (s32)this);
        /* matching device: keeps the two ways to add an index apart. */
        asm("" : "+r"(at));
        u128 position = world[3];
        ++i;
        u128 point = ((Matrix *)(joints + (at->endJoints[0] << 6)))->row[3];
        u128 right = world[0];
        end->position = (*(HitSphere **)((s32)&spheres + offset))->center =
            plusPosition(plusZ(plusY(timesX(right, point), world[1], point), world[2], point), position);
        ++end;
    } while (i < 2);
}
