#include "common.h"
#include "m2c_macros.h"

void func_0041A3B0(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK D_006A32A8;

void boss_DemoProxy_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x60) = &D_006A32A8;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
