#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
void CTask_kill();
M2C_UNK spriteLayers_delete();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK Layout_clear();
M2C_UNK operator_delete();

/* Removes the text lines and pictures of the list of sound effects. */
void SoundMenu_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s2;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = 7;
    var_s2 = arg0;
loop_1:
    if (!(SHandle_isAlive(M2C_FIELD(var_s0, s32 *, 0x18)) & 0xFF)) {
        goto block_3;
    }
    CTask_kill(SHandle_h2p(M2C_FIELD(var_s0, s32 *, 0x18)));
block_3:
    var_s1 -= 1;
    var_s0 += 1;
    if (var_s1 >= 0) {
        goto loop_1;
    }
    var_s0 = *var_s2;
    if (var_s0 == NULL) {
        goto block_6;
    }
    Layout_clear(var_s0);
    operator_delete(var_s0);
block_6:
    spriteLayers_delete(0x11);
    return;
}
