#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setPictureFlags(s32, s32, M2C_UNK);

/* Shows the border, title and help of the pause menu without its four lines, while the picture fades or a line's
 * screen is about to open. */
void mgsPauseMenu_drawFrame(s32 arg0, void *arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg1;
    var_s1 = 1;
    do {
        var_s1 -= 1;
        Layout_setPictureFlags(arg0, M2C_FIELD(var_s0, s32 *, 0), 8);
        Layout_setPictureFlags(arg0, M2C_FIELD(var_s0, s32 *, 0xE0), 8);
        var_s0 += 0x10;
    } while (var_s1 >= 0);
}
