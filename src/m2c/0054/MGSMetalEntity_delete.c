#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023F9A0();
M2C_UNK func_0023FB28();
M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_0028197C();
M2C_UNK Octaword_fromText();
M2C_UNK func_0041A3B0();
M2C_UNK func_00549948();
extern s32 D_00693B1C;
extern M2C_UNK Entity_vtable;
extern M2C_UNK D_006A31C0;
extern M2C_UNK MGSMetalEntity_vtable;
extern M2C_UNK D_006FB448;

void MGSMetalEntity_delete(M2C_UNK **arg0) {
    u8 sp[0x20];
    s32 temp_s0;
    void *temp_s2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &MGSMetalEntity_vtable;
    temp_s2 = (u8 *)arg0 + 0x340;
    if (M2C_FIELD(arg0, s32 *, 0x264) != 0) {
        temp_s0 = func_00281870();
        Octaword_fromText(sp, &D_006FB448);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x264));
    }
    if (M2C_FIELD(arg0, u8 *, 0x35D) != 0) {
        func_0023FB28(temp_s2);
    }
    D_00693B1C = 0;
    func_0023F9A0(temp_s2);
    M2C_FIELD(arg0, M2C_UNK **, 0x300) = &D_006A31C0;
    func_00549948((u8 *)arg0 + 0x300);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
