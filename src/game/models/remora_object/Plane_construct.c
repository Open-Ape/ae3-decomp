/*
 * Plane::Plane(a, b, c): the plane through three points: its normal, of length 1, and the distance in the last element. The
 * constructor stands twice in the executable.
 *
 * The functions are in a file of their own because they do not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

static inline Vec sum_xyz(Vec v) {
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

/* Plane through three points: n = unit((b-a) x (c-a)), w = -dot(n, a). */
static __inline__ __attribute__((always_inline))
void plane_from_points(s128 *plane, Vec point, Vec b, Vec c) {
    register Vec a asm("vf2") = point;
    register Vec n asm("vf3");
    Vec len, dot;
    union {int i; float f;} distance;
    register Vec cross asm("vf1");

    b = __builtin_mips5900_vsub(15, b, a, b);
    c = __builtin_mips5900_vsub(15, c, a, c);
    cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(b, c), c, b);
    len = sum_xyz(__builtin_mips5900_vmul(15, cross, cross, cross));
    __asm__("vrsqrt Q,$vf0w,%1x\n\tvwaitq\n\tvmulq.xyzw %0,%2,Q" : "=j"(n) : "0"(len), "j"(cross));
    dot = sum_xyz(__builtin_mips5900_vmul(15, n, a, n));

    register s128 normal asm("$14") = (s128)n;
    register s128 projection asm("$13") = (s128)dot;
    __asm__("sll %0,%1,0" : "=&r"(distance.i) : "r"(projection));
    distance.f = -distance.f;
    *plane = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(distance.i, normal)), normal);
}

void Plane_construct_base(s128 *plane, Vec a, Vec b, Vec c) {
    plane_from_points(plane, a, b, c);
}

void Plane_construct(s128 *plane, Vec a, Vec b, Vec c) {
    plane_from_points(plane, a, b, c);
}
