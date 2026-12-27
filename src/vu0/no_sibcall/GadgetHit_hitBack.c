#include "common.h"

/* matching device: keep the final call and epilogue with -fno-optimize-sibling-calls. */

typedef float v4sf __attribute__((vector_size(16)));

void PlayerBody_reportHit(void *, s32, s128, s128);
s32 PlayerBody_startHitStop(void *, s32);
u32 PlayerEffects_playReflect(void *, s128, s128, f32);
s32 playerEffects_playSurfaceHit(s128, s128, s32, s32, s32);

/* Reports a wall contact or plays a reflection effect with four frames of hit stop, then requests the surface sound. */
void GadgetHit_hitBack(u8 *self, s128 pos, s128 dir, s32 id)
{
    u8 *obj = *(u8 **)(self + 0x2C);
    s32 flags = *(s32 *)(obj + 0x48C);
    if (!(flags & 0x2000)) {
        s32 flags2 = self[0x38];
        if (!(flags2 & 1)) {
            PlayerBody_reportHit(obj, 1, pos, dir);
        } else {
            /* matching device: read the VU constant register to form a zero vector. */
            register v4sf vf0 asm("vf0");
            obj[0x475] = 0;
            *(s32 *)(obj + 0x48C) = flags | 0x2000;
            PlayerBody_startHitStop(obj, 4);
            v4sf zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
            v4sf neg = __builtin_mips5900_vsub(15, zero, (v4sf)dir, zero);
            PlayerEffects_playReflect(obj + 0x3D0, pos, (s128)neg, 1.0f);
        }
        playerEffects_playSurfaceHit(pos, dir, id, 0, 1);
    }
}
