#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();
M2C_UNK func_00108930();
M2C_UNK func_0010DF0C();
M2C_UNK func_002762BC();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006B9220;

void func_004454B4(void *arg0) {
    u8 sp[0x20];
#ifdef VERSION_SCPS_15096
    func_0010DF0C(arg0 + 0x94);
    func_001043E8(arg0, 0x12, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xE0), 0xD);
#else
    func_0010DF0C(arg0 + 0xA4);
    func_001043E8(arg0 + 0x10, 0x12, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xF0), 0xD);
#endif
    Octaword_fromText(sp, &D_006B9220);
    func_00108930(sp);
}
