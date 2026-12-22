#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_0050897C(void *, s32);                 /* extern */
M2C_UNK func_00508DE4(void *);                      /* extern */
extern void *D_006AF340;

void func_0024D030(s32 arg0, s32 arg1) {
    void *temp_v0;

    if (D_006AF340 == NULL) {
        temp_v0 = func_0041B800(0x464);
        func_00508DE4(temp_v0);
        D_006AF340 = temp_v0;
    }
    func_0050897C(D_006AF340 + (arg0 << 5), arg1);
}
