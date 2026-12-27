#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_setFlags(s32, M2C_UNK);
M2C_UNK Layout_setPictureFrame(s32, s32, f32);

/* Shows the line that asks to press start, blinking every 120 frames, with an effect that runs once. */
void mgsTitleScreen_drawStart(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t7;
    s32 temp_t7_2;

    Layout_setPictureFrame(arg1, M2C_FIELD(arg2, s32 *, 0), (f32) M2C_FIELD(arg2, s32 *, 8));
    temp_t7 = M2C_FIELD(arg2, s32 *, 8) + 1;
    M2C_FIELD(arg2, s32 *, 8) = temp_t7;
    if (temp_t7 >= 0x78) {
        M2C_FIELD(arg2, s32 *, 8) = 0;
    }
    Layout_setPictureFrame(arg1, M2C_FIELD(arg2, s32 *, 0x10), (f32) M2C_FIELD(arg2, s32 *, 0x18));
    temp_t7_2 = M2C_FIELD(arg2, s32 *, 0x18) + 1;
    M2C_FIELD(arg2, s32 *, 0x18) = temp_t7_2;
    if (temp_t7_2 >= 0x78) {
        M2C_FIELD(arg2, s32 *, 0x18) = 0x78;
    }
    Layout_setFlags(arg1, 8);
}
