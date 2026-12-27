#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequest_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK PlayerDieCamera_vtable;

void PlayerDieCamera_delete(M2C_UNK **arg0) {
    *arg0 = &PlayerDieCamera_vtable;
    CameraRequest_destruct_base(arg0);
    operator_delete(arg0);
}
