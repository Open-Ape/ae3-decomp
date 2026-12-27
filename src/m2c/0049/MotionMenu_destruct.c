#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
void CTask_kill();
M2C_UNK spriteLayers_delete();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK Layout_clear();
M2C_UNK operator_delete();

/* Removes the menu's pictures and its six lines of text when the monkey screen closes. */
void MotionMenu_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 i;

    var_s1 = arg0;
    Layout_clear(*arg0);
    var_s0 = *var_s1;
    if (var_s0 == NULL) {
        goto block_2;
    }
    Layout_clear(var_s0);
    operator_delete(var_s0);
block_2:
    var_s0 = var_s1;
    i = 5;
loop_3:
    if (!(SHandle_isAlive(M2C_FIELD(var_s0, s32 *, 0x3C)) & 0xFF)) {
        goto block_5;
    }
    CTask_kill(SHandle_h2p(M2C_FIELD(var_s0, s32 *, 0x3C)));
block_5:
    i -= 1;
    var_s0 += 1;
    if (i >= 0) {
        goto loop_3;
    }
    spriteLayers_delete(0x11);
    return;
}
