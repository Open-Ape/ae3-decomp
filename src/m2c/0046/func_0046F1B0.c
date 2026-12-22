#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();    /* extern */
M2C_UNK func_00108930();                      /* extern */
M2C_UNK func_0010DF0C();                         /* extern */
M2C_UNK func_002762BC();                /* extern */
M2C_UNK func_0035AB88();           /* extern */
extern M2C_UNK D_006BF080;

void func_0046F1B0(void *arg0) {
    u8 sp[0x20];
    func_0010DF0C(arg0 + 0x94);
    func_001043E8(arg0, 0x14, 1);
    func_002762BC(M2C_FIELD(arg0, s32 *, 0xE0), 0xD);
    func_0035AB88(sp, &D_006BF080);
    func_00108930(sp);
}
