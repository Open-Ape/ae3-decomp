/* Tests whether an actor is inside an upright box, given by its center and size. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the loads. */
struct Body {
    u8 pad[0x210];
    Vec pos;
    u8 pad220[0xA0];
    Vec boxPos;
    s128 boxSize;
};

extern "C" s32 MGSPlayerBody_isInDeathVolume(Body *);

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

s32 MGSPlayerBody_isInDeathVolume(Body *self)
{
    Vec offset = sub(self->pos, self->boxPos);
    s128 p = (s128)offset;
    s128 size = self->boxSize;
    f32 sizeX = getX(size), sizeY = getY(size), sizeZ = getZ(size);
    f32 halfX = sizeX * 0.5f, halfY = sizeY * 0.5f, halfZ = sizeZ * 0.5f;
    f32 x = getX(p), y = getY(p), z = getZ(p);
    if (-halfX < x && x < halfX && -halfY < y && y < halfY && -halfZ < z && z < halfZ)
        return 1;
    return 0;
}
