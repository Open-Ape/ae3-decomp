#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequest_destruct_base();
M2C_UNK PlayerDie_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK PlayerDieNoEnergy_vtable;
extern M2C_UNK PlayerDieCamera_vtable;
extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

void PlayerDieNoEnergy_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerDieNoEnergy_vtable;
    var_s0 = arg0;
#ifndef VERSION_SCPS_15096
    M2C_FIELD(arg0, M2C_UNK **, 0x4C) = &PlayerDieCamera_vtable;
    CameraRequest_destruct_base((u8 *)arg0 + 0x4C);
#endif
    PlayerDie_destruct_base(var_s0);
    operator_delete(var_s0);
    return;
}
