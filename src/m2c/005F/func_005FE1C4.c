#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C898(s32, f32);                    /* extern */
M2C_UNK func_00267F8C(void *, s128 *);              /* extern */
s128 *func_0037A1CC(s32);                           /* extern */

void func_005FE1C4(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), s8 *, 0x30) = 1;
    func_00267F8C(M2C_FIELD(arg0, void **, 0x44), func_0037A1CC(M2C_FIELD(arg0, s32 *, 0x14) + 0x660));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s8 *, 0x30) = 1;
    func_00267F8C(M2C_FIELD(arg0, void **, 0x48), func_0037A1CC(M2C_FIELD(arg0, s32 *, 0x14) + 0x660));
    func_0023C898(M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s32 *, 0xFC), M2C_FIELD(arg0, f32 *, 0x4C));
}
