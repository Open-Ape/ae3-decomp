#include "common.h"
#include "m2c_macros.h"

M2C_UNK ModelHolder_setShown();
extern s32 currentPlayer;

void PlayerBody_setModel(void *arg0, void *arg1) {
    void *temp_t7;
    void *var_s0;

    M2C_FIELD(arg0, void **, 0x2E4) = arg1;
    var_s0 = arg0;
    ModelHolder_setShown(arg1, 1);
    temp_t7 = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x2E4), void **, 4);
    M2C_FIELD(temp_t7, s32 *, 0xC) = (s32) currentPlayer;
    M2C_FIELD(var_s0, void **, 0x2E8) = M2C_FIELD(temp_t7, void **, 0);
    return;
}
