#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* A center in XYZ with the radius in W; names are inferred from the distance test. */
typedef u128 Sphere;
struct SphereVector { Sphere *_M_start, *_M_finish, *_M_end_of_storage; };

extern "C" f32 Vector_dot(Vec, Vec);

static inline f32 radius(Sphere sphere)
{
    Words w = __builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)sphere, (Pair)(u128)0));
    f32 result;
    /* matching device: extract the low word after rotating W into place. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(w));
    return result;
}

static inline f32 distance(Sphere a, Sphere b)
{
    Vec delta = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
    return __builtin_sqrtf(Vector_dot(delta, delta));
}

static inline bool touches(Sphere a, f32 radiusA, Sphere b)
{
    f32 radiusB = radius(b);
    return distance(a, b) < radiusA + radiusB;
}

/* Returns 2 when the list is empty or one of its spheres touches the given one, otherwise 0.
 * matching device: the loop is written with labels. The return and the hit case stand between the end test and
 * the comparison, which keeps the epilogue in the middle of the function; a structured loop puts it last. */
extern "C" s32 SceneZonesImpl_getStateOfSphere(SphereVector *self, Sphere sphere)
{
    s32 result = 2;
    Sphere *it;
    f32 ownRadius;
    Sphere *first = self->_M_start;
    if (first == self->_M_finish)
        goto done;
    result = 0;
    it = first;
    ownRadius = radius(sphere);
next:
    if (it != self->_M_finish)
        goto compare;
done:
    return result;
hit:
    result = 2;
    goto done;
compare:
    if (!touches(sphere, ownRadius, *it++))
        goto next;
    goto hit;
}
