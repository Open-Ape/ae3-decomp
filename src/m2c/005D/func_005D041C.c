#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378728();                         /* extern */
M2C_UNK func_0038A084();                         /* extern */
M2C_UNK func_0038A424();              /* extern */
extern M2C_UNK D_007175A8;

void func_005D041C(void *arg0) {
    s32 temp_s1;
    void **temp_t7;

    temp_s1 = (s32)((u8 *)arg0 + 0x100);
    func_00378728(M2C_FIELD(arg0, s32 *, 0x70));
    temp_t7 = M2C_FIELD(arg0, void ***, 0xF0);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, s32 (**)(void *, void *), 4)(temp_t7, (u8 *)temp_t7 + 0x10);
    }
    func_0038A084(temp_s1);
    if (M2C_FIELD(arg0, u8 *, 0xE4) != 0) {
        func_0038A424(temp_s1, &D_007175A8);
    }
}
