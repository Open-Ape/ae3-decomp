#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);
M2C_UNK func_00378B88(M2C_UNK **);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK MagnetCameraEntity_vtable;

void MagnetCameraEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &MagnetCameraEntity_vtable;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x1D8);
    if (temp_t6 != 0) {
        func_0020B944(temp_t6);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x1E0);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
