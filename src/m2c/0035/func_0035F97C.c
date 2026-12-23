#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2MemInit();
M2C_UNK func_003C6F88();
M2C_UNK func_003F6118();
M2C_UNK func_003F6148();
M2C_UNK func_003F63B0();
M2C_UNK func_003F63E0();
M2C_UNK func_003F64D0();
M2C_UNK func_003F64D8();
M2C_UNK func_003F6540();
M2C_UNK func_003F65A8();
M2C_UNK func_003F6698();
M2C_UNK func_003F6700();
M2C_UNK func_003F6768();
M2C_UNK func_003F6948();
M2C_UNK func_003F6998();
M2C_UNK func_003F98F0();
M2C_UNK func_003FC100();
M2C_UNK func_003FD1A0();
M2C_UNK func_003FFC58();
M2C_UNK func_00400470();
M2C_UNK func_00401C28();
M2C_UNK func_00403078();
M2C_UNK EnableIntc();
extern s32 D_00635480;

void func_0035F97C(void) {
#ifndef VERSION_SCPS_15096
    M2C_UNK var_a0;
#endif

    func_003F63E0(0);
    func_003FC100(0);
    func_003F6148(0);
#ifdef VERSION_SCPS_15096
    func_003F63B0(0x3C);
#else
    var_a0 = 0x32;
    switch (D_00635480) {
    case 0:
    case 2:
        var_a0 = 0x3C;
    case 1:
        break;
    default:
        goto block_5;
    }
    func_003F63B0(var_a0);
block_5:
#endif
    func_003F6998(0);
    func_003F98F0(0);
    func_003FD1A0(0);
    func_00401C28(0);
    func_00400470(0);
    func_003F64D0(0);
    func_00403078(0);
    Sg2MemInit();
    func_003F6118(0x880);
    _ZN11SoundStream4initEv();
    EnableIntc(3);
    func_003F64D8(0, 0x1FFFFF);
    func_003F64D8(1, 0x1DFFFF);
    func_003F6540(0, 0x104);
    func_003F6540(1, 0x104);
    func_003F65A8(0, 0x1E);
    func_003F65A8(1, 0x1E);
    func_003F6700(0, 0);
    func_003F6700(1, 0);
    func_003F6698(0, 0);
    func_003F6698(1, 0);
    func_003F6768(0);
    func_003F6768(1);
    func_003FFC58(0);
    func_003F6948();
    func_003C6F88(0);
    return;
}
