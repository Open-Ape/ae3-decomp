#include "common.h"
#include "m2c_macros.h"

/* The two name arguments each use a pair of quadwords on the stack. */
typedef struct { s128 a, b; } Name;
typedef struct { u32 mt[624]; s32 mti; } MTState;

void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, Name *, s32, s32, f32);
void Puppet_setRate(void *, u32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);
u32 Random_next(MTState *);
extern f32 game_pictureTime;
extern MTState gameRandom;
extern Name D_006FBF00, D_006FBF20;

/* Moves the hero during a radio call: mostly a calm motion, now and then one to four repeats of a second, faster one. */
s32 mgsCodecScreen_playTalkMotion(void *self)
{
    Name name;
    if (M2C_FIELD(self, f32 *, 0x2B4) == 0.0f) {
        if (M2C_FIELD(self, s32 *, 0x2A8) > 0) {
            void *obj = M2C_FIELD(self, void **, 0x298);
            Name *copy = &name;
            *copy = D_006FBF00;
            if (Puppet_setMotion(obj, &name, 0, 0, 0.0f))
                Puppet_applyMotions(obj);
            M2C_FIELD(self, f32 *, 0x2B8) = Puppet_getMotionLength(obj, 0, 0);
            Puppet_setRate(M2C_FIELD(self, void **, 0x298), 0, 2.0f);
            M2C_FIELD(self, f32 *, 0x2B8) *= 0.5f;
        } else {
            void *obj = M2C_FIELD(self, void **, 0x298);
            Name *copy = &name;
            *copy = D_006FBF20;
            if (Puppet_setMotion(obj, &name, 0, 0, 0.0f))
                Puppet_applyMotions(obj);
            M2C_FIELD(self, f32 *, 0x2B8) = Puppet_getMotionLength(obj, 0, 0);
        }

        f32 frame = game_pictureTime;
        /* matching device: finish the frame load before reloading the duration. */
        asm volatile("" ::: "memory");
        f32 duration = M2C_FIELD(self, f32 *, 0x2B8);
        /* matching device: issue the target load before preparing the flag in t7. */
        void *target;
        asm("lw %0,%1" : "=r"(target) : "m"(M2C_FIELD(self, void **, 0x298)));
        register s32 on asm("t7");
        asm volatile("li %0,1" : "=r"(on) : "r"(target));
        M2C_FIELD(target, u8 *, 0xF0) = on;
        M2C_FIELD(self, f32 *, 0x2B8) = duration - frame;
    }

    f32 elapsed = M2C_FIELD(self, f32 *, 0x2B4) + game_pictureTime;
    M2C_FIELD(self, f32 *, 0x2B4) = elapsed;
    if (M2C_FIELD(self, f32 *, 0x2B8) <= elapsed) {
        s32 count = M2C_FIELD(self, s32 *, 0x2A8) - 1;
        M2C_FIELD(self, s32 *, 0x2A8) = count;
        if (count < -1 && !(Random_next(&gameRandom) & 0x100000)) {
            M2C_FIELD(self, s32 *, 0x2A8) = ((Random_next(&gameRandom) >> 5) & 3) + 1;
        }
        M2C_FIELD(self, f32 *, 0x2B4) = 0.0f;
        return 1;
    }
    return 0;
}
