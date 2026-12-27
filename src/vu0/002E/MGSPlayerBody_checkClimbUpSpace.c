#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: VU constant register */
register v4sf vz asm("vf0");

typedef struct { u8 pad[0x2C]; u8 hit; } Result;
void LineHit_constructAnyRadius(Result *, v4sf, v4sf, f32, int, int, int);

/* While he hangs from an edge, tests for free space on top of it: 0 if he can pull himself up, -1 if something is in
 * the way. */
s32 MGSPlayerBody_checkClimbUpSpace(v4sf *obj)
{
    Result r;
    v4sf axis, p, d;
    axis = __builtin_mips5900_vsub(13, vz, vz, axis);
    axis = __builtin_mips5900_vaddbc(2, vz, vz, 8, axis);
    axis = __builtin_mips5900_vmulf(15, axis, 5.0f, axis);
    p = __builtin_mips5900_vadd(15, obj[0x21], axis, p);
    d = __builtin_mips5900_vmulf(15, obj[0x34], 3.0f, d);
    d = __builtin_mips5900_vsub(15, p, d, d);
    LineHit_constructAnyRadius(&r, p, d, 3.0f, 0, 0, 0);
    return r.hit ? -1 : 0;
}
