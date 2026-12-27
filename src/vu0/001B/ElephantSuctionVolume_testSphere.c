#include "common.h"
void nav_makePlane(s128 *, const s128 *, const s128 *, const s128 *);
void ElephantSuctionVolume_makeCorners(s128 *, f32, f32);
extern const s32 D_006D5B20[][3];

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: read the constant w lane from vf0. */
register v4sf vz asm("vf0");
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }

static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }

static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }

/* matching device: move the low word to a scalar register. */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }

/* During suction, accepts the waist position if it is no more than one radius beyond any of the six faces. */
s32 ElephantSuctionVolume_testSphere(void *self, const s128 *matrix, const s128 *point, f32 h, f32 w, f32 radius)
{
    s128 vertices[8];
    s128 plane;
    s128 *p;
    s128 v;
    s128 product;
    s128 sum;
    s32 face;
    s32 count;
    s32 remaining;
    s32 result;
    const s32 *indices;

    /* matching device: retain the eight empty vertex constructor iterations. */
    count = 7;
    do {
        count--;
    } while (count != -1);

    ElephantSuctionVolume_makeCorners(vertices, h, w);
    p = vertices;
    remaining = 7;
    do {
        v = *p;
        remaining--;
        *p = EE_vmaddw_xyzw(
            EE_vmaddaz_xyzw(
                EE_vmadday_xyzw(EE_vmulax_xyzw(matrix[0], v), matrix[1], v),
                matrix[2], v),
            matrix[3], (s128)vz);
        p++;
    } while (remaining >= 0);

    face = 0;
next_plane:
    indices = D_006D5B20[face];
    face++;
    nav_makePlane(&plane, &vertices[indices[0]], &vertices[indices[1]], &vertices[indices[2]]);
    f32 cutoff = -radius;
    /* matching device: keep the plane offset in f2 across the vector reduction. */
    register f32 height asm("$f2") = WordFloat(EE_wordx(EE_prot3w(EE_pcpyud(plane, 0))));
    product = EE_vmul_xyzw(plane, *point);
    result = 0;
    sum = EE_vaddy_xyw(product, product);
    s32 dot;
    /* matching device: extract the dot product in its own transfer register. */
    __asm__("sll %0,%1,0" : "=r"(dot) : "0"(EE_vaddz_xyzw(sum, sum)));
    if (!(WordFloat(dot) + height < cutoff)) {
        if (face >= 6)
            result = 1;
        else
            goto next_plane;
    }
    return result;
}
