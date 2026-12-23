#include "common.h"
#include "m2c_macros.h"

M2C_UNK ParalyzerEntity_onKill();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ParalyzerEntity_vtable;

void ParalyzerEntity_destruct(M2C_UNK **arg0) {
    *arg0 = &ParalyzerEntity_vtable;
    ParalyzerEntity_onKill(arg0);
    *arg0 = &Entity_vtable;
}
