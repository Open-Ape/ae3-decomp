#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00108930();
M2C_UNK func_0010DF0C();
M2C_UNK func_002762BC();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006C0860;

void boss_Specter_virtual_70(void *arg0) {
    u8 sp[0x20];
    func_0010DF0C(arg0 + 0x94);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xE0), 0xD);
    Octaword_fromText(sp, &D_006C0860);
    func_00108930(sp);
}
