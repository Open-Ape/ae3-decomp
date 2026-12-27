/* matching device: -Os -G0 -fno-optimize-sibling-calls retains the return after MGSMetalBody_pushCorners. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void MGSMetalBody_pushCorners(void *, s128, f32);
s32 Random_nextPositive(M2C_UNK *);
f32 Random_float(M2C_UNK *, f32, f32);
extern M2C_UNK gameRandom;

/* Knocks the body lightly at a random place in most frames, so that it trembles; more bits in the mask make it more
 * frequent, the last argument stronger. */
void MGSMetalBody_shakeRandomly(void *self, s32 mask, f32 t)
{
    f32 y;
    f32 x;

    if (!(M2C_FIELD(self, s32 *, 0x280) & 0x40000000) && (Random_nextPositive(&gameRandom) & mask)) {
        x = Random_float(&gameRandom, -1.0f, 1.0f) * 20.0f;
        y = Random_float(&gameRandom, 0.0f, 1.0f) * 50.0f + 20.0f;
        /* matching device: use EE ppacw to assemble the four float lanes in the argument register. */
        MGSMetalBody_pushCorners(self,
                      m2c_ee_ppacw_bits(
                          m2c_ee_ppacw_bits(1.0f, Random_float(&gameRandom, -1.0f, 1.0f) * 60.0f),
                          m2c_ee_ppacw_bits(y, x)),
                      t);
    }
}
