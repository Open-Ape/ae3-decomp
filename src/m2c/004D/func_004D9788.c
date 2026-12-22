#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C16C(void *);                      /* extern */
M2C_UNK func_004D9A50(void *);                      /* extern */
extern M2C_UNK D_006ADAA8;

void func_004D9788(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADAA8;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    func_004D9A50(arg0 + 0x10);
    func_0038C16C(arg0 + 0x70);
}
