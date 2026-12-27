#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setPictureFlags(s32, s32, M2C_UNK);

/* Shows the bars at the upper and lower edge of the title for one frame. */
void mgsTitleScreen_drawCrop(s32 arg0, s32 arg1, void *arg2) {
    Layout_setPictureFlags(arg1, M2C_FIELD(arg2, s32 *, 0), 8);
    Layout_setPictureFlags(arg1, M2C_FIELD(arg2, s32 *, 0x10), 8);
}
