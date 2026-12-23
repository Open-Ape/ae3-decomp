#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();
M2C_UNK func_00108930();
M2C_UNK func_002762BC();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006BDAE0;

void boss_Pink_virtual_78(void *arg0) {
    u8 sp[0x20];
    func_001043E8(arg0, 0x11, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xE0), 0xD);
    Octaword_fromText(sp, &D_006BDAE0);
    func_00108930(sp);
    M2C_FIELD(arg0, s8 *, 0x7B) = 0;
}
