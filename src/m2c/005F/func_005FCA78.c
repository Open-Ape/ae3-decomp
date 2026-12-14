#include "common.h"
#include "m2c_macros.h"
void func_00378728();
s32 func_00378974();

void func_005FCA78(void *arg0) {
    u8 sp[0x20];
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x14);
    func_00378974(sp, M2C_FIELD(arg0, s32 *, 0x40));
    M2C_FIELD(temp_s1, s128 *, 0x890) = (*(s128 *)(sp + 0));
    M2C_FIELD(temp_s1, s128 *, 0x8A0) = (*(s128 *)(sp + 16));
    func_00378728(M2C_FIELD(arg0, s32 *, 0x40));
}
