#include "common.h"
#include "placeholder.h"

extern u8 *D_00693CA8;
extern "C" s32 effects_setHidden(s32);
extern "C" s32 Scene_setHidden(s32, s32);

/* Starts the radio call with this text and hides the normal scene; option 1 lets it ring first, 2 shows the pictures
 * of Campbell and the "doc". */
extern "C" void mgsCodecScreen_startCall(u8 *arg0, s32 arg1) {
    s32 temp_13;
    s32 temp_15;
    u8 *temp_17;

    temp_17 = D_00693CA8;
    FIELD(temp_17, s128, 0x40) = (s128) FIELD(arg0, s128, 0);
    FIELD(temp_17, s128, 0x50) = (s128) FIELD(arg0, s128, 0x10);
    Scene_setHidden(FIELD(temp_17, s32, 0x294), 1);
    Scene_setHidden(FIELD(temp_17, s32, 0x290), 0);
    effects_setHidden(1);
    temp_13 = FIELD(temp_17, s32, 0x2A4);
    FIELD(temp_17, s32, 0x2A0) = 0;
    temp_15 = temp_13 & ~7;
    FIELD(temp_17, s16, 0x29C) = 0;
    FIELD(temp_17, s32, 0x2A4) = temp_15;
    FIELD(temp_17, s32, 0x2BC) = 0;
    if ((arg1 & 1 & 0xFF) && (temp_13 & 0x8000)) {
        FIELD(temp_17, s32, 0x2A4) = (s32) (temp_15 | 2);
    }
    if (arg1 & 2) {
        FIELD(temp_17, s32, 0x2A4) = (s32) (FIELD(temp_17, s32, 0x2A4) | 4);
    }
}
