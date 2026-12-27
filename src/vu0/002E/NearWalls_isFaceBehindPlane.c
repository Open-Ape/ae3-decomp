#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

typedef struct {
    v4sf *verts;
} Mesh2E5;

/* low word of a 128-bit value as float: qmfc2 (by the compiler), sll x,x,0, mtc1 */
static inline f32 GetX_2E5FBC(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Tells whether no corner of a wall triangle lies in front of a plane given by point and normal. */
s32 NearWalls_isFaceBehindPlane(Mesh2E5 *m, s32 idx, v4sf p, v4sf n)
{
    s32 j;

    for (j = 0; j < 3; j++) {
        v4sf v, l, d;
        v = __builtin_mips5900_vsub(15, m->verts[idx * 5 + j], p, v);
        l = __builtin_mips5900_vmul(15, v, v, l);
        l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
        l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
        l = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), l);
        d = __builtin_mips5900_vmul(15, n, l, d);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        if (0.0f < GetX_2E5FBC(d))
            return 0;
    }
    return 1;
}
