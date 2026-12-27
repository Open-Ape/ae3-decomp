#include "common.h"
#include "m2c_macros.h"

s32 mgsHintScreen_isClosed();
s32 mgsCodecScreen_isFinished();
M2C_UNK mgsPause_openMenu();
M2C_UNK Layout_setFlags(s32, M2C_UNK);
M2C_UNK Layout_setPictureFrame(s32, s32, f32);

/* Shows background, grid and ring behind the pause menu, first with the ring opening; hidden while a radio call or the
 * hint list is shown. */
void mgsPauseBackground_update(void *arg0) {
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40);
    if (temp_t7 >= 0) {
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x44);
        switch (temp_t6) {                          /* irregular */
        case 0:
            Layout_setPictureFrame(M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x20), (f32) temp_t7);
            Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x34), 8);
            Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x38), 8);
            Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x3C), 8);
            temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x40) + 1;
            M2C_FIELD(arg0, s32 *, 0x40) = temp_t7_2;
            if (temp_t7_2 >= 0xB) {
                M2C_FIELD(arg0, s32 *, 0x40) = 0xA;
                M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + 1);
                mgsPause_openMenu();
                return;
            }
            break;
        case 1:
            if ((mgsCodecScreen_isFinished() != 0) && (mgsHintScreen_isClosed() != 0)) {
                Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x34), 8);
                Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x38), 8);
                Layout_setFlags(M2C_FIELD(arg0, s32 *, 0x3C), 8);
                return;
            }
            break;
        }
    }
}
