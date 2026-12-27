#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequest_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK PlayerSpringDamageCamera_vtable;

void PlayerSpringDamageCamera_delete(M2C_UNK **arg0) {
    *arg0 = &PlayerSpringDamageCamera_vtable;
    CameraRequest_destruct_base(arg0);
    operator_delete(arg0);
}
