#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_001DFE7C();
M2C_UNK func_001F2138(s32);
M2C_UNK func_001F23D4(s32);
M2C_UNK func_00204154();
M2C_UNK func_0020422C();
s32 func_00207F84();
M2C_UNK func_002376B0();
M2C_UNK func_00246738();
M2C_UNK func_00246AD4(s32);
M2C_UNK func_0025588C();
M2C_UNK func_00255B6C();
M2C_UNK func_002707C8();
M2C_UNK func_00270B24(s32, s32);
s32 func_00271710();
s32 func_0029157C();
M2C_UNK func_00291738(s32);
M2C_UNK func_002EAEA4();
M2C_UNK func_002EB054();
M2C_UNK func_003626D8();
s32 func_003713F8(s32, QuadwordPair);
extern QuadwordPair D_006E03D0;

void func_004DE2B4(s32 arg0) {
    s32 temp_s0;

    func_003626D8();
    temp_s0 = arg0 + 0x10;
    func_001F23D4(temp_s0);
    func_001F2138(temp_s0);
    func_0020422C();
    if (func_00207F84() != 0) {
        func_002EB054();
    }
    func_002707C8();
    func_00270B24(temp_s0, func_003713F8(func_00271710(), COPY_QUADWORD_PAIR(D_006E03D0)));
    if (func_00207F84() == 0) {
        func_002376B0();
        func_00291738(func_0029157C());
    }
    func_00255B6C();
    func_00246738();
    func_00246AD4(temp_s0);
    func_001DFE7C();
    if (func_00207F84() != 0) {
        func_002EAEA4();
    }
    func_00204154();
    func_0025588C();
}
