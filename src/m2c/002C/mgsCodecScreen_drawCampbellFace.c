#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags(M2C_UNK **, M2C_UNK);
M2C_UNK Layout_setPictureFrame(M2C_UNK **, s32, f32);

/* Shows the picture of Campbell in the first call, together with that of the "doc", probably the professor. */
void mgsCodecScreen_drawCampbellFace(void *arg0) {
    s32 temp_t7;

    Layout_setPictureFrame(M2C_FIELD(arg0, M2C_UNK ***, 0x280), M2C_FIELD(arg0, s32 *, 0x214), (f32) M2C_FIELD(arg0, s32 *, 0x21C));
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x21C) + 1;
    M2C_FIELD(arg0, s32 *, 0x21C) = temp_t7;
    if (M2C_FIELD(arg0, s32 *, 0x218) < temp_t7) {
        M2C_FIELD(arg0, s32 *, 0x21C) = 0;
    }
    Layout_setFlags(M2C_FIELD(arg0, M2C_UNK ***, 0x280), 8);
}
