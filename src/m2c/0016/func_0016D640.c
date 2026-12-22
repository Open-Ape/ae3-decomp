#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00441F40(void *);                      /* extern */
extern M2C_UNK D_006A6198;

void func_0016D640(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A6198;
    func_00441F40(arg0 + 0x10);
    func_00441F40(arg0 + 0x50);
    func_00441F40(arg0 + 0x90);
    func_00441F40(arg0 + 0xD0);
    M2C_FIELD(arg0, s32 *, 0x118) = 0;
}
