#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);
M2C_UNK GrenadeEntity_onKill();
extern M2C_UNK Entity_vtable;
extern M2C_UNK GrenadeEntity_vtable;

void GrenadeEntity_delete(M2C_UNK **arg0) {
    *arg0 = &GrenadeEntity_vtable;
    GrenadeEntity_onKill(arg0);
    *arg0 = &Entity_vtable;
    func_0041A3B0(arg0);
}
