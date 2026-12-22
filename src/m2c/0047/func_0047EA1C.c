#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0010D040(void *);                      /* extern */
M2C_UNK func_0027651C(void *, M2C_UNK);             /* extern */

void func_0047EA1C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x130) == 1) {
        func_0027651C(M2C_FIELD(arg0, void **, 0xE0), 0);
        func_0027651C(M2C_FIELD(arg0, void **, 0x124), 0);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s32 *, 0xA4) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x124), s32 *, 0xA4) = 0;
        func_0010D040(arg0 + 0x140);
    }
    func_001043E8(arg0, 2, 1);
}
