#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();
M2C_UNK func_0016525C();
M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_0028197C();
M2C_UNK Octaword_fromText();
M2C_UNK func_0041A3B0();
M2C_UNK func_004FBFD4();
M2C_UNK func_004FBFE4();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ShockWaveEntity_vtable;
extern M2C_UNK D_006E9C50;

void ShockWaveEntity_delete(void *arg0) {
    u8 sp[0x20];
    s32 temp_s0;
    s32 temp_t7;
    s32 temp_t7_2;
    void *temp_s2;

    M2C_FIELD(arg0, s32 *, 0) = (s32)&ShockWaveEntity_vtable;
    if (M2C_FIELD(arg0, s32 *, 0x108) != 0) {
        temp_s0 = func_00281870();
        Octaword_fromText(sp, &D_006E9C50);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x108));
    }
    temp_s2 = (u8 *)arg0 + 0x10C;
    if (func_001651E4(temp_s2) != 0) {
        func_0016525C(temp_s2, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
    func_004FBFD4(M2C_FIELD(arg0, s32 *, 0xFC), M2C_FIELD(arg0, s32 *, 0x100), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0xFC);
    func_004FBFE4(temp_t7, (s32) (M2C_FIELD(arg0, s32 *, 0x104) - temp_t7) >> 3);
    func_004FBFD4(M2C_FIELD(arg0, s32 *, 0xF0), M2C_FIELD(arg0, s32 *, 0xF4), 0);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0xF0);
    func_004FBFE4(temp_t7_2, (s32) (M2C_FIELD(arg0, s32 *, 0xF8) - temp_t7_2) >> 3);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
    func_0041A3B0(arg0);
}
