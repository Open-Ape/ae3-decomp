#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();
M2C_UNK func_00108930();
M2C_UNK func_002762BC();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006B9220;

void boss_Blue2_virtual_68(void *arg0) {
    u8 sp[0x20];
    func_001043E8(arg0, 5, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xE0), 0xD);
    Octaword_fromText(sp, &D_006B9220);
    func_00108930(sp);
}
