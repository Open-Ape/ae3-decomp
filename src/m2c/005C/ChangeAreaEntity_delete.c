#include "common.h"
#include "m2c_macros.h"

void func_0037D6B8();
M2C_UNK func_00381D38();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ChangeAreaEntity_vtable;

void ChangeAreaEntity_delete(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    *(void **)var_s0 = &ChangeAreaEntity_vtable;
    func_0037D6B8((u8 *)arg0 + 0x1E8);
    func_00381D38((u8 *)var_s0 + 0x1E4);
    *(void **)var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
