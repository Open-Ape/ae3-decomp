#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00441F40(void *);                      /* extern */
extern M2C_UNK D_006AB688;

void func_001991A0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AB688;
    func_00441F40(arg0 + 0x20);
}
