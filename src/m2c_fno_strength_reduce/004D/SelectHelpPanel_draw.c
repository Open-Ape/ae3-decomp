/* matching device: -fno-strength-reduce preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void Layout_setFlags();
void Layout_clearPictureFlags();
void Layout_setFrame(void **, f32);

/* Shows the help line of the character choice each frame, without the pictures for cancel unless its flag is set, and
 * advances its animation to the end. */
void SelectHelpPanel_draw(void *arg0) {
    f32 temp_f1;
    f32 var_f0;
    s32 var_s0;

    Layout_setFlags(M2C_FIELD(arg0, void ***, 0), 8);
    Layout_setFrame(M2C_FIELD(arg0, void ***, 0), M2C_FIELD(arg0, f32 *, 4));
    if (M2C_FIELD(arg0, u8 *, 0x18) == 0) {
        for (var_s0 = 0; var_s0 < 4; var_s0++) {
            u8 *entry = (u8 *)arg0 + (var_s0 << 2);
            Layout_clearPictureFlags(M2C_FIELD(arg0, void ***, 0),
                          M2C_FIELD(entry, s32 *, 8), 0xC);
        }
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 4);
    var_f0 = M2C_FIELD(*M2C_FIELD(arg0, void ***, 0), f32 *, 8) - 1.0f;
    if (!(var_f0 <= temp_f1)) {
        var_f0 = temp_f1 + 1.0f;
    }
    M2C_FIELD(arg0, f32 *, 4) = var_f0;
}
