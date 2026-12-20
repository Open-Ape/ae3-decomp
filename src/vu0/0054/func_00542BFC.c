/* matching device: -mvu0-use-vf1-vf31 for the vector subtraction. */
#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: move the high pair down for the Z test. */
static inline s128 highPair(s128 v)
{
    return (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
}

/* matching device: rotate Y into the low word. */
static inline s128 rotate(s128 v)
{
    return (s128)__builtin_mips5900_prot3w((v4si)v);
}

/* matching device: use all four lanes of the VU subtraction. */
static inline s128 subtract(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a);
}

/* matching device: extract the low word as float bits in a general register. */
static inline f32 lane(s128 v)
{
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

/* The strict comparisons suggest a point test against box half-extents. */
s32 func_00542BFC(void *self, s128 position)
{
    /* matching device: reserve four vector slots in the stack frame. */
    volatile s128 temp[4];
    s32 hit = 0;
    s128 size = M2C_FIELD(self, s128 *, 0x30);
    s128 point = subtract(position, M2C_FIELD(self, s128 *, 0x20));
    f32 halfZ = lane(highPair(size));
    f32 z = lane(highPair(point));
    f32 halfY = lane(rotate(size));
    f32 y = lane(rotate(point));
    f32 halfX = lane(size);
    f32 x = lane(point);
    if (-halfX < x && x < halfX && -halfY < y && y < halfY && -halfZ < z && z < halfZ) {
        hit = 1;
        M2C_FIELD(self, s32 *, 0xB4) |= 1;
    }
    return hit != 0;
}
