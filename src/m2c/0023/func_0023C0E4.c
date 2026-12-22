#include "common.h"
#include "m2c_macros.h"

void *func_0036EDAC();     /* extern */
M2C_UNK func_0036EDE8();                      /* extern */
M2C_UNK func_004FC190();                      /* extern */
extern M2C_UNK D_006EA118;
extern M2C_UNK D_006EA148;

void func_0023C0E4(void *arg0, s32 arg1) {
    void *temp_t7;
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x6C) < arg1) {
        temp_t7 = M2C_FIELD(arg0, void **, 0x70);
        if (temp_t7 != NULL) {
            func_0036EDE8(temp_t7);
        }
        temp_v0 = func_0036EDAC(arg1 << 6, &D_006EA148, &D_006EA118);
        M2C_FIELD(arg0, s32 *, 0x6C) = arg1;
        M2C_FIELD(arg0, void **, 0x70) = temp_v0;
        func_004FC190(arg0);
    }
}
