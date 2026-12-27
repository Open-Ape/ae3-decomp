#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags(M2C_UNK **, M2C_UNK);
M2C_UNK Layout_setPictureFrame(M2C_UNK **, s32, f32);

/* Shows the picture of Snake with its running interference during a call in which the hero stands on the other side. */
void mgsCodecScreen_drawSnakeFace(void *arg0) {
    s32 temp_t7;

    Layout_setPictureFrame(M2C_FIELD(arg0, M2C_UNK ***, 0x284), M2C_FIELD(arg0, s32 *, 0x234), (f32) M2C_FIELD(arg0, s32 *, 0x23c));
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x23c) + 1;
    M2C_FIELD(arg0, s32 *, 0x23c) = temp_t7;
    if (M2C_FIELD(arg0, s32 *, 0x238) < temp_t7) {
        M2C_FIELD(arg0, s32 *, 0x23c) = 0;
    }
    Layout_setFlags(M2C_FIELD(arg0, M2C_UNK ***, 0x284), 8);
}
