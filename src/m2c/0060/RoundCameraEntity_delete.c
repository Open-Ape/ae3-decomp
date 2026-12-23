#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();
M2C_UNK func_00378B88();
M2C_UNK func_0041A3B0();
M2C_UNK func_0060E9A4();
extern M2C_UNK Entity_vtable;
extern M2C_UNK RoundCameraEntity_vtable;

void RoundCameraEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &RoundCameraEntity_vtable;
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x128);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00378B88(var_s0);
    func_0041A3B0(var_s0);
block_2:
    func_0020B944(M2C_FIELD(var_s1, s32 *, 0x12C));
    func_0060E9A4((u8 *)var_s1 + 0x110);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(var_s1);
    return;
}
