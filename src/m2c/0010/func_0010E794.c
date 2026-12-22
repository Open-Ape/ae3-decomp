#include "common.h"
#include "m2c_macros.h"

void *(***func_0015DCDC(s32, s32))(M2C_UNK);        /* extern */
M2C_UNK func_00267F8C();                 /* extern */
M2C_UNK func_00278014();                            /* extern */

void func_0010E794(void *arg0) {
    switch (M2C_FIELD(arg0, s32 *, 0x1CC)) {
    case 0:
        func_00278014(arg0);
        func_00267F8C(M2C_FIELD(arg0, s32 *, 0x1C), (u8 *)arg0 + 0x180);
        break;
    case 1:
        func_00278014(arg0);
        break;
    }
}
