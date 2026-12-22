#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B5640(void *);                      /* extern */
M2C_UNK func_00441F40(void *);                      /* extern */
M2C_UNK func_004D9A50(void *);                      /* extern */
extern M2C_UNK D_006AFC00;

void func_005264FC(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFC00;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = -1;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    func_004D9A50(arg0 + 0x28);
    func_004D9A50(arg0 + 0x88);
    func_004D9A50(arg0 + 0xE8);
    func_004D9A50(arg0 + 0x148);
    func_002B5640(arg0 + 0x1B0);
    func_00441F40(arg0 + 0x200);
    M2C_FIELD(arg0, s32 *, 0x240) = 0;
}
