#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove();         /* extern */
M2C_UNK func_005B3C84();     /* extern */
M2C_UNK func_005B4AD8();                      /* extern */
extern void *D_00697D28;

void func_003590A8(void) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(D_00697D28, void **, 8);
    func_005B3C84(M2C_FIELD(temp_s1, void **, 4), M2C_FIELD(temp_s1, void **, 8), 0);
    func_005B4AD8(temp_s1 + 0x10);
    temp_s2 = M2C_FIELD(temp_s1, void **, 4);
    temp_s0 = M2C_FIELD(temp_s1, void **, 8);
    memmove(temp_s2, temp_s0, 0);
    M2C_FIELD(temp_s1, void **, 8) = (void *) (M2C_FIELD(temp_s1, void **, 8) - (((s32) (temp_s0 - temp_s2) >> 2) * 4));
}
