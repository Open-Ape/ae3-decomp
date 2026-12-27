#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef struct {
    s128 p, q;
    u8 pad[8];
    s32 index;
    u8 valid;
} Result;

void LineHit_construct(Result *, Vec, Vec, s32, s32, s32);
void *getWallAttribute(s32);
void playerEffects_playSurfaceHit(s128, s128, void *, u8, u8);

/* Tests a line centered on the supplied point and requests the selected impact effects at the surface it hits. */
void PlayerEffects_probeSurfaceHit(void *unused, Vec a, Vec b, u8 x, u8 y)
{
    Result r;
    Vec sum = __builtin_mips5900_vadd(15, a, b, a);
    Vec delta = __builtin_mips5900_vsub(15, a, b, a);
    LineHit_construct(&r, delta, sum, 0, 0, 0);
    if (r.valid) {
        s128 p = r.p, q = r.q;
        void *object = getWallAttribute(r.index);
        playerEffects_playSurfaceHit(p, q, object, x, y);
    }
}
