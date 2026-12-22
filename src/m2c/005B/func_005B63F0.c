#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0(s32);                         /* extern */

void func_005B63F0(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    func_001015D0(M2C_FIELD(arg0, s32 *, 0x1C));
    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, -4);
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_t6;
    M2C_FIELD(arg0, void **, 0x24) = (void *) (temp_t7 - 4);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_t6 + 0x200);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (temp_t6 + 0x1FC);
}
