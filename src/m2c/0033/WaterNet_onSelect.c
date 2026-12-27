#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
void MotionPart_construct();
void MotionClip_construct();
M2C_UNK MotionPlayer_queueMotion(s32, M2C_UNK *, M2C_UNK, f32);
void *MotionPlayer_reset();
s32 MotionPlayer_clearQueue();
void *gadget_getModelName();
void PlayerBody_setHold();
extern M2C_UNK D_0070F650;

/* Called when the player takes the water net into his hands at the start of swimming; plays its rest motion. */
void WaterNet_onSelect(void *arg0) {
    u8 sp[0x90] __attribute__((aligned(16)));
    void *var_s0;
    void *var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = (sp + 0x80);
    var_s2 = (sp + 0x40);
    PlayerBody_setHold(M2C_FIELD(arg0, s32 *, 0x6C), 1);
    gadget_getModelName((sp + 0x20), &D_0070F650);
    *(Key *)sp = *(const Key *)(sp + 0x20);
    MotionPart_construct(var_s0);
    {
        /* matching device: keep the a2 argument live during call setup. */
        __typeof__(var_s0) arg = var_s0;
        __asm__("" : "+r"(arg));
        MotionClip_construct(var_s2, sp, arg);
    }
    MotionPlayer_queueMotion(MotionPlayer_clearQueue(MotionPlayer_reset(M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s1, void **, 4), void **, 4), s32 *, 8))), var_s2, 5, 1.0f);
}
