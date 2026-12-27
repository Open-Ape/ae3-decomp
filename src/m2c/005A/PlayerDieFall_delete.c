#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequest_destruct_base();
M2C_UNK PlayerDie_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK PlayerDieFall_vtable;
extern M2C_UNK PlayerDieFallCamera_vtable;
extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

void PlayerDieFall_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerDieFall_vtable;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x40) = &PlayerDieFallCamera_vtable;
    CameraRequest_destruct_base((u8 *)arg0 + 0x40);
    PlayerDie_destruct_base(var_s0);
    operator_delete(var_s0);
    return;
}
