#include "common.h"
#include "m2c_macros.h"

f32 SoundConfig_getMusicVolume(s32, f32);
M2C_UNK Sg2Sequence_setParam();
extern s32 D_006981A8;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* Sends the volume, with the one from the options multiplied in, to the sound library; in every frame while the music
 * plays. */
void BgmTask_applyVolume(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    Sg2Sequence_setParam(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), 2, (s32) EE_fminn(EE_fmaxx((f32) (M2C_FIELD(temp_s0, f32 *, 0x28) * SoundConfig_getMusicVolume(D_006981A8, (f32) M2C_FIELD(temp_s0, s32 *, 0x10) * 0.007874016f) * 127.0f), 0.0f), 127.0f), 0);
}
