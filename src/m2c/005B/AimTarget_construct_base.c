#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_construct();
M2C_UNK AimTarget_refresh();
extern M2C_UNK AimTarget_vtable;

/* Makes the common part of a target: which object it is, how it was searched and how well it was aimed at. */
void AimTarget_construct_base(void *arg0, s32 arg1, void *arg2, f32 fparg0) {
    f32 var_f20;
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0);
    var_f20 = fparg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &AimTarget_vtable;
    M2C_FIELD(var_s0, s128 *, 0x40) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x50) = (s128) M2C_FIELD(arg2, s128 *, 0x20);
    EntityHandle_construct(arg0 + 0x60, arg1);
    M2C_FIELD(var_s0, f32 *, 0x68) = var_f20;
    AimTarget_refresh(var_s0);
}
