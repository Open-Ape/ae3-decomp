#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a, b; } Name;
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, const Name *, s32, s32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);
extern const f32 game_pictureTime;
extern Name D_006FBEE0;

/* Lets the hero put the radio away at the end of a call; returns 1 when the motion is over. */
s32 mgsCodecScreen_playEndMotion(void *self)
{
    Name name;
    f32 duration;
    f32 elapsed;
    s32 finished;
    void *target;

    if (M2C_FIELD(self, f32 *, 0x2B4) == 0.0f) {
        target = M2C_FIELD(self, void **, 0x298);
        name = D_006FBEE0;
        if (Puppet_setMotion(target, &name, 0, 0, 0.0f) != 0) {
            Puppet_applyMotions(target);
        }
        duration = Puppet_getMotionLength(target, 0, 0);
        M2C_FIELD(self, f32 *, 0x2B8) = duration;
        /* matching device: keep the duration store before reloading the target. */
        __asm__("" : "+r"(self));
        M2C_FIELD(M2C_FIELD(self, void **, 0x298), _Bool *, 0xF0) = 0;
        M2C_FIELD(self, f32 *, 0x2B8) = (f32) (duration - game_pictureTime);
    }
    finished = 1;
    elapsed = M2C_FIELD(self, f32 *, 0x2B4) + game_pictureTime;
    M2C_FIELD(self, f32 *, 0x2B4) = elapsed;
    if (!(M2C_FIELD(self, f32 *, 0x2B8) <= elapsed)) {
        finished = 0;
    }
    return finished;
}
