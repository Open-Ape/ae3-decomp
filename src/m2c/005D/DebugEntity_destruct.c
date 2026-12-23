#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252C38(s32);
s32 func_00252E1C();
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_00281994(s32);
M2C_UNK func_005D3DEC(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK DebugEntity_vtable;

void DebugEntity_destruct(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &DebugEntity_vtable;
    func_00252C38(func_00252E1C());
    func_002801EC(func_00281994(func_00281870()), M2C_FIELD(arg0, s32 *, 0x180));
    func_005D3DEC(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
