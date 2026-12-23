#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE420();
M2C_UNK func_001EE590();
void func_001F0268();
M2C_UNK func_002A7AF8();
M2C_UNK func_002A8B74();
M2C_UNK *func_003704E8();
s32 func_0037052C();
M2C_UNK func_0041A3B0();
extern s32 Entity_vtable;
extern s32 TravelDemoManagerEntity_006B7120_vtable;
extern M2C_UNK D_006B7158;
extern M2C_UNK D_006B7178;

void TravelDemoManagerEntity_006B7120_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK ***, 0) = &TravelDemoManagerEntity_006B7120_vtable;
    if (!(func_0037052C(M2C_FIELD(arg0, s32 *, 0xA0)) & 0xFF)) {
        goto block_2;
    }
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0xA0)));
block_2:
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0xE0);
    if (var_s0 == NULL) {
        goto block_4;
    }
    func_002A7AF8(var_s0);
    func_0041A3B0(var_s0);
    M2C_FIELD(arg0, M2C_UNK ***, 0xE0) = NULL;
block_4:
    func_001EE590((u8 *)arg0 + 0x110);
    M2C_FIELD(arg0, M2C_UNK **, 0x110) = &D_006B7158;
    func_001EE420((u8 *)arg0 + 0x110);
    M2C_FIELD(arg0, M2C_UNK **, 0xFC) = &D_006B7178;
    func_002A8B74((u8 *)arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK ***, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
    return;
}
