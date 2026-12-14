#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00377E50(s32, void *, M2C_UNK);        /* extern */
M2C_UNK func_0037D93C(s32, M2C_UNK *);              /* extern */
void func_005CCDBC(void *arg0);                     /* static */
s8 func_005CCE74(void *arg0);                       /* static */
extern s128 D_0071A7D0;
extern s128 D_0071A7E0;
extern M2C_UNK D_0071A7F0;

void func_005F2834(void *arg0) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, void ***, 4);
    func_0037D93C(M2C_FIELD(*temp_a0, s32 (**)(void **, s128), 8)(temp_a0, D_0071A7D0), &D_0071A7F0);
    temp_a0_2 = M2C_FIELD(arg0, void ***, 4);
    M2C_FIELD(arg0, _Bool *, 0x50) = 1;
    func_00377E50(M2C_FIELD(*temp_a0_2, s32 (**)(void **, s128), 8)(temp_a0_2, D_0071A7E0), arg0 + 0x30, 1);
}
