#include "common.h"
#include "m2c_macros.h"

typedef struct S S;
f32 PlayerBody_getFlatSpeed(S *);
s32 PlayerEffects_raiseDust(void *, s32);
f32 Random_nextFloat(void *);
f32 Random_float(void *, f32, f32);

extern s32 gameRandom;

/* Raises dust under the player now and then while a slide or a pull goes on. */
void PlayerEffects_updateSlide(void *self)
{
    u8 *owner = M2C_FIELD(self, u8 **, 0);

    if (!owner[0x851] && M2C_FIELD(self, f32 *, 0x30) > 0.0f) {
        if (!(PlayerBody_getFlatSpeed((S *)owner) < 10.0f) && Random_nextFloat(&gameRandom) > 0.8f) {
            s32 previous = M2C_FIELD(owner, s32 *, 0x844);
            f32 sample = Random_float(&gameRandom, 0.0f, 2.0f);
            s32 flag = 1;
            if (sample != 0.0f) {
                flag = 0;
            }
            M2C_FIELD(owner, s32 *, 0x844) = flag;
            PlayerEffects_raiseDust(owner + 0x3D0, 0);
            M2C_FIELD(owner, s32 *, 0x844) = previous;
        }
        M2C_FIELD(self, f32 *, 0x30) -= M2C_FIELD(owner, f32 *, 0x460);
    }
}
