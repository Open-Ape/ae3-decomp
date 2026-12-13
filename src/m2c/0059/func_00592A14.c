#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026B4A0(s32);
M2C_UNK func_0031C628(void *, M2C_UNK);
M2C_UNK func_003327B0(void *, void *);
M2C_UNK func_0033A08C(void *);
M2C_UNK func_0033A270(s32, void *, void *, M2C_UNK);
M2C_UNK func_0033BE88(void *, void *, void *, M2C_UNK);
extern void *D_00697168;
extern M2C_UNK D_006B26C0;
extern M2C_UNK D_0070CBB8;

void func_00592A14(void *arg0, s32 arg1) {
    u8 workspace[0x40] __attribute__((aligned(16)));
    void *temp_s4;

    func_003327B0(workspace, &D_0070CBB8);
    temp_s4 = arg0 + 0x80;
    func_0033BE88(arg0, workspace, workspace, 0);
    M2C_FIELD(arg0, s32 *, 0x6C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x70) = 0xD;
    M2C_FIELD(arg0, s8 *, 0x74) = 0;
    M2C_FIELD(arg0, s8 *, 0x75) = 0;
    M2C_FIELD(arg0, s8 *, 0x76) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B26C0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    func_0033A08C(temp_s4);
    func_0031C628(arg0 + 0xB4, 2);
    D_00697168 = arg0;
    func_0026B4A0(*M2C_FIELD(arg0, s32 **, 4));
    func_003327B0(workspace + 0x20, &D_0070CBB8);
    func_0033A270((s32) temp_s4, workspace + 0x20, workspace + 0x20, 1);
    func_0026B4A0(M2C_FIELD(arg0, s32 *, 0x80));
}
