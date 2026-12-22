#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
M2C_UNK func_00508804();            /* extern */
M2C_UNK func_00508DE4();                      /* extern */
extern void *D_006AF340;

void func_0024D0F4(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    if (D_006AF340 == NULL) {
        temp_v0 = func_0041B800(0x464);
        func_00508DE4(temp_v0);
        D_006AF340 = temp_v0;
    }
    func_00508804(D_006AF340 + (arg0 << 5), arg1, arg2);
}
