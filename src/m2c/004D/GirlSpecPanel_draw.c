#include "common.h"
#include "m2c_macros.h"

void Layout_setFlags(void *, s32);
void Layout_setOffset(void *, f32, f32);
void Layout_setFrame(s32, f32);
M2C_UNK Layout_clearPictureFlags(void *, s32, M2C_UNK);

/* Shows the panel about the girl each frame; it slides in from the other side while she is marked and out again
 * otherwise. */
void GirlSpecPanel_draw(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 limit;

    Layout_setFlags(M2C_FIELD(arg0, void **, 0), 8);
    limit = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC);
    if (limit <= temp_f1) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f1 + 1.0f);
    }
    Layout_setFrame((s32) M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, f32 *, 0xC));
    Layout_setOffset(M2C_FIELD(arg0, void **, 0), 0.001f - M2C_FIELD(arg0, f32 *, 8), 0.0f);
    if (M2C_FIELD(arg0, u8 *, 4) != 0) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 8) * 0.86f;
        M2C_FIELD(arg0, f32 *, 8) = temp_f0;
        if (temp_f0 <= 0.001f) {
            M2C_FIELD(arg0, f32 *, 8) = 0.001f;
        }
    } else {
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 8) * 1.92f;
        M2C_FIELD(arg0, f32 *, 8) = temp_f0_2;
        if (temp_f0_2 >= 0.5f) {
            M2C_FIELD(arg0, f32 *, 8) = 0.5f;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x14) != 0) {
        return;
    }
    Layout_clearPictureFlags(M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, s32 *, 0x18), 8);
}
