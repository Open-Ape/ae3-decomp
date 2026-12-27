#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsCodecScreen_initTrack(void *, s32, M2C_UNK *, M2C_UNK);
M2C_UNK Layout_setPictureTextureFrame(s32, s32, f32);
extern M2C_UNK D_006FC0B0;
extern M2C_UNK D_006FC0C0;

/* Finds the two pictures of the blinking call sign by name when the radio screen is loaded. */
void mgsCodecScreen_findCallTracks(s32 arg0, void *arg1) {
    mgsCodecScreen_initTrack(arg1, arg0, &D_006FC0B0, 1);
    mgsCodecScreen_initTrack(arg1 + 0x10, arg0, &D_006FC0C0, 1);
    Layout_setPictureTextureFrame(arg0, M2C_FIELD(arg1, s32 *, 0x10), 1.0f);
}
