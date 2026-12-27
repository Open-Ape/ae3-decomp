/*
 * One function of collision_detector.cpp.
 * matching device: only with -fno-expensive-optimizations the number t and the branch after it come out as in the original.
 */
#include "game/collision/collision_detector.h"

extern "C" s32 i3d_intersectSphereSegment(simd::Vector *start, simd::Vector *way, simd::Vector *sphere, f32 *enter, f32 *leave);

/* The test returns 0x100 if the line hits at all, and 1 if it begins outside: then the hit is where it enters, else where it
 * leaves the sphere. The normal has the length of the radius; CollisionDetectorImpl_castLine makes it 1. */
void SpherePrim::hitByLine(const LineQuery *query, f32 *nearest, simd::Vector *point, simd::Vector *normal, void **hitObject,
                           s32 *hitShape, s32 *hitAttribute)
{
    simd::Vector start, way, middle;
    f32 enter, leave;
    Vec from = query->start;
    start = from;
    Vec direction = __builtin_mips5900_vsub(15, query->end, from, query->end);
    middle.quad = center.quad;
    u128 saved = (u128)direction;
    /* matching device: the direction stays in a register of its own across the call. */
    asm("" : "+r"(saved));
    way.quad = (u128)direction;
    s32 result = i3d_intersectSphereSegment(&start, &way, &middle, &enter, &leave);
    s32 outside = result & 1;
    /* matching device: the two parts of the result are kept apart. */
    asm("" : "+r"(outside), "+r"(result));
    if (result & 0x100) {
        f32 t = (outside & 0xFF) ? enter : leave;
        Vec step = __builtin_mips5900_vmulf(15, (Vec)saved, t, (Vec)saved);
        if (t < *nearest) {
            /* matching device: the start is read only now. */
            asm("");
            Vec hit = __builtin_mips5900_vadd(15, query->start, step, query->start);
            s32 number = shape;
            void *owner = object;
            /* matching device: both are read before the first result is written. */
            asm("");
            *hitShape = number;
            *nearest = t;
            s32 row = attribute;
            asm("");
            point->quad = (u128)hit;
            *hitObject = owner;
            *hitAttribute = row;
            normal->quad = (u128)__builtin_mips5900_vsub(15, hit, (Vec)center.quad, hit);
        }
    }
}
