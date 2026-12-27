#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK operator_delete();
extern M2C_UNK enemy_MonkeyUfo_ParalyzerListener_vtable;

/* Destroys the object that is told about hits of the paralyzing ray and gives its memory back. */
void enemy_MonkeyUfo_ParalyzerListener_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &enemy_MonkeyUfo_ParalyzerListener_vtable;
    EntityHandle_destruct((u8 *)arg0 + 4);
    operator_delete(var_s0);
    return;
}
