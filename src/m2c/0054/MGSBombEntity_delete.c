#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_0028197C();
M2C_UNK Octaword_fromText();
M2C_UNK func_0041A3B0();
M2C_UNK func_00544F58();
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSBombEntity_vtable;
extern M2C_UNK D_006F9918;

void MGSBombEntity_delete(M2C_UNK **arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &MGSBombEntity_vtable;
    if (M2C_FIELD(arg0, s32 *, 0x7C) != 0) {
        temp_s0 = func_00281870();
        Octaword_fromText(sp, &D_006F9918);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x7C));
    }
    func_00544F58(arg0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
