#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252C38();
s32 func_00252E1C();
M2C_UNK func_002801EC();
void *func_00281870();
s32 func_00281994();
M2C_UNK func_0041A3B0();
M2C_UNK func_005D3DEC();
extern M2C_UNK Entity_vtable;
extern M2C_UNK DebugEntity_vtable;

void DebugEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &DebugEntity_vtable;
    var_s0 = arg0;
    func_00252C38(func_00252E1C());
    func_002801EC(func_00281994(func_00281870()), M2C_FIELD(var_s0, s32 *, 0x180));
    func_005D3DEC((u8 *)var_s0 + 0x58);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
