/* Two functions of PointTween (mover.h) that keep a point at a distance. matching device: a file of its own because of
 * -fno-schedule-insns (build.flags). */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/mover_functions.h"
#include "game/player/turning.h"

/* The x of a vector. matching device: as getX, in the same register. */
static inline f32 lowOf(Vector v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "0"(v));
    return x;
}

/* The vector with another y, as withY. matching device: with other types. */
static inline VectorWords level(VectorWords v, f32 y)
{
    VectorWords low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    VectorHalves high = __builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)v);
    return (VectorWords)__builtin_mips5900_pcpyld(high, (VectorHalves)low);
}

/* matching device: simd_getY, called with a vector of the vector unit. */
#define heightOf ((f32 (*)(Vector))simd_getY)

/* A point that is nearer to the center than the distance is pushed away from it. Returns 1 if it was moved. */
s32 PointTween_keepAway(PointTween *self, Vector center, f32 distance)
{
    Vector point = (Vector)withY(self->flat.value, self->height.value);
    register Vector way asm("vf3") = subtract(center, point);
    register Vector square asm("vf2") = __builtin_mips5900_vmul(15, way, way, way);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    asm("" : "+j"(square));
    s32 nearer = 1;
    if (!(__builtin_sqrtf(lowOf(square)) < distance))
        nearer = 0;
    if ((u8)nearer) {
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
        square = __builtin_mips5900_vmulf(15, way, inverse, square);
        /* matching device: the registers, and the moves between them. */
        asm("mfc1 %0,%1" : "=r"(distance) : "f"(distance), "j"(square));
        f32 zero;
        asm("mtc1 $0,%0" : "=f"(zero) : "r"(distance));
        register Vector longer asm("vf1") = __builtin_mips5900_vmulf(15, square, distance, square);
        register u128 place asm("a0") = (u128)__builtin_mips5900_vsub(15, center, longer, longer);
        asm("" : "+r"(place));
        self->flat.time = self->flat.duration = zero;
        VectorWords flat = level((VectorWords)place, zero);
        (VectorWords &)self->flat.start = flat;
        (VectorWords &)self->flat.value = flat;
        (VectorWords &)self->flat.end = flat;
        f32 height = heightOf((Vector)place);
        self->height.time = zero;
        self->height.end = self->height.value = self->height.start = height;
        self->height.duration = zero;
        return 1;
    }
    return 0;
}

/* A point that is farther away than the distance is pulled to the center. Returns 1 if it was moved. */
s32 PointTween_keepWithin(PointTween *self, Vector center, f32 distance)
{
    Vector point = (Vector)withY(self->flat.value, self->height.value);
    register Vector way asm("vf3") = subtract(point, center);
    register Vector square asm("vf2") = __builtin_mips5900_vmul(15, way, way, way);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    asm("" : "+j"(square));
    s32 farther = 1;
    if (!(__builtin_sqrtf(lowOf(square)) > distance))
        farther = 0;
    if ((u8)farther) {
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
        square = __builtin_mips5900_vmulf(15, way, inverse, square);
        /* matching device: the registers, and the moves between them. */
        asm("mfc1 %0,%1" : "=r"(distance) : "f"(distance), "j"(square));
        f32 zero;
        asm("mtc1 $0,%0" : "=f"(zero) : "r"(distance));
        register Vector longer asm("vf1") = __builtin_mips5900_vmulf(15, square, distance, square);
        register u128 place asm("a0") = (u128)__builtin_mips5900_vadd(15, center, longer, longer);
        asm("" : "+r"(place));
        self->flat.time = self->flat.duration = zero;
        VectorWords flat = level((VectorWords)place, zero);
        (VectorWords &)self->flat.start = flat;
        (VectorWords &)self->flat.value = flat;
        (VectorWords &)self->flat.end = flat;
        f32 height = heightOf((Vector)place);
        self->height.time = zero;
        self->height.end = self->height.value = self->height.start = height;
        self->height.duration = zero;
        return 1;
    }
    return 0;
}
