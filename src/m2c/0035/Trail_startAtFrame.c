#include "common.h"
#include "m2c_macros.h"
void EffectHandle_remove(u16 *);
void *EffectHandle_following(u16 *);
/* matching device: copy the effect handle as one unaligned word. */
typedef struct __attribute__((packed)) { s32 word; } Effect;
void effects_playAt(void *, const void *, s128);
void Octaword_fromText(void *, const char *);

/* Starts the trail effect as soon as the motion of the player has reached the frame that is set for it. */
void Trail_startAtFrame(void *arg0, f32 fparg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_v0;

    if (M2C_FIELD(arg0, const char **, 0x40) != 0) {
        if ((M2C_FIELD(arg0, u8 *, 0x48) == 0) && (M2C_FIELD(arg0, f32 *, 0x4C) <= fparg0)) {
            temp_s1 = arg0 + 0x44;
            M2C_FIELD(arg0, u8 *, 0x48) = 1U;
            EffectHandle_remove(temp_s1);
            Octaword_fromText((sp + 0x10), M2C_FIELD(arg0, const char **, 0x40));
            effects_playAt(sp, (sp + 0x10), (s128)0);
            *(Effect *)temp_s1 = *(Effect *)sp;
            temp_v0 = EffectHandle_following(temp_s1);
            M2C_FIELD(temp_v0, void **, 0xC) = arg0 + 0x20;
            M2C_FIELD(temp_v0, void **, 0x10) = arg0 + 0x30;
            M2C_FIELD(temp_v0, void **, 8) = arg0;
            M2C_FIELD(temp_v0, s32 *, 0) = (s32) M2C_FIELD(arg0, f32 *, 0x50);
            M2C_FIELD(temp_v0, s32 *, 4) = 1;
        }
    }
}
