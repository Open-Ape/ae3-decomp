#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK LaserState_vtable;

void LaserState_delete(M2C_UNK **arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &LaserState_vtable;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x1A0) = 0;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
