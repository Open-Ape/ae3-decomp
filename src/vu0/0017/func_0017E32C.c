#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: VU constant */
register v4sf vz asm("vf0");

static inline s128 EE_pcpyld(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b);
}

static inline s128 EE_pcpyud(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b);
}
/* matching device: interleave the low word of a scalar and a vector */

static inline s128 EE_pextlw(f32 a, s128 b)
{
    s128 t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(a), "r"(b));
    return t;
}

static inline s128 EE_prot3w(s128 a)
{
    return (s128)__builtin_mips5900_prot3w((v4si)a);
}

static inline s128 EE_vaddy_xyw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x);
}

static inline s128 EE_vaddz_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x);
}
#define EE_vfzero() ((s128)vz)

static inline s128 EE_vmul_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmul(15, x, y, x);
}

static inline s128 EE_vmulq_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vmulf(15, x, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, y, 1)), x);
}

static inline s128 EE_vsub_xyzw(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

void func_0017E32C(void *self, s128 *position, s128 *direction)
{
    s128 posXY;
    s128 posYZ;
    s128 dirYZ;
    s128 posXZ;
    s128 dirXZ;
    s128 unit;
    s128 squaresYZ;
    s128 partialYZ;
    s128 input;
    s128 squaresXZ;
    s128 partialXZ;
    /* matching device: load the default direction directly into vf1. */
    register v4sf source asm("vf1");
    s128 packed;
    s128 squares;
    s128 partial;
    s128 sourceSquares;
    s128 sourcePartial;
    s128 normal;
    s128 flat;
    s128 lo;
    s128 hi;
    s128 normalized;
    s32 mode;

    unit = EE_vfzero();

    if (M2C_FIELD(self, _Bool *, 0x69) != 0) {
        mode = M2C_FIELD(self, s32 *, 0x5C);
        switch (mode) {
        case 1:
            posYZ = *position;
            *position = EE_pcpyld(EE_pcpyud(posYZ, posYZ), EE_prot3w(EE_pextlw(0, posYZ)));
            dirYZ = *direction;
            lo = EE_prot3w(EE_pextlw(0, dirYZ));
            hi = EE_pcpyud(dirYZ, dirYZ);
normalizePacked:
            packed = (EE_pcpyld(hi, lo));
            squaresYZ = EE_vmul_xyzw(packed, packed);
            partialYZ = EE_vaddy_xyw(squaresYZ, squaresYZ);
            normalized = EE_vmulq_xyzw(packed, EE_vaddz_xyzw(partialYZ, partialYZ));
            *direction = normalized;
            return;

        case 0:
            input = *direction;
            squares = EE_vmul_xyzw(input, input);
            partial = EE_vaddy_xyw(squares, squares);
            normalized = EE_vmulq_xyzw(input, EE_vaddz_xyzw(partial, partial));
            *direction = normalized;
            return;

        case 3:
            posXY = *position;
            *position = EE_pcpyld(EE_prot3w(EE_pextlw(0, EE_pcpyud(posXY, posXY))), posXY);
            lo = *direction;
            hi = EE_prot3w(EE_pextlw(0, EE_pcpyud(lo, lo)));
            goto normalizePacked;

        case 2:
            posXZ = *position;
            *position = EE_pcpyld(EE_pcpyud(posXZ, posXZ), EE_pextlw(0, posXZ));
            dirXZ = *direction;
            flat = (EE_pcpyld(EE_pcpyud(dirXZ, dirXZ), EE_pextlw(0, dirXZ)));
            squaresXZ = EE_vmul_xyzw(flat, flat);
            partialXZ = EE_vaddy_xyw(squaresXZ, squaresXZ);
            normalized = EE_vmulq_xyzw(flat, EE_vaddz_xyzw(partialXZ, partialXZ));
            *direction = normalized;
            return;
        }
    } else {
        source = *(const v4sf *)position;
        asm("" : : "j"(source));
        sourceSquares = EE_vmul_xyzw((s128)source, (s128)source);
        sourcePartial = EE_vaddy_xyw(sourceSquares, sourceSquares);
        normal = EE_vmulq_xyzw((s128)source, EE_vaddz_xyzw(sourcePartial, sourcePartial));
        *direction = normal;
        if (M2C_FIELD(self, _Bool *, 0x6B) != 0) {
            *direction = EE_vsub_xyzw(EE_vsub_xyzw(unit, unit), normal);
        }
    }
}
