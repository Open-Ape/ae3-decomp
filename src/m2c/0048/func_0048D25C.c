#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010A86C(s32);                         /* extern */
M2C_UNK func_0010EFE0(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0023964C(s32);                         /* extern */
extern M2C_UNK D_006C22C0;

void func_0048D25C(void *arg0) {
    u8 temp_t6;

    func_0010A86C(arg0 + 0x194);
    func_0023964C(arg0 + 0x17C);
    temp_t6 = M2C_FIELD(arg0, u8 *, 0x190);
    if ((temp_t6 == 1) && (M2C_FIELD(arg0, s32 *, 0x17C) == temp_t6)) {
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006C22C0);
        M2C_FIELD(arg0, u8 *, 0x190) = 0U;
    }
}
