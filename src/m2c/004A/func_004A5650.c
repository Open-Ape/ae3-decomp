#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017C27C(void *, s32);                 /* extern */
M2C_UNK func_004A0F30();                            /* extern */
M2C_UNK func_004A1270();                            /* extern */
extern M2C_UNK D_006A6FF8;
extern M2C_UNK D_006A71B8;
extern M2C_UNK D_006A7228;
extern M2C_UNK D_006A7298;
extern M2C_UNK D_006A7308;
extern M2C_UNK D_006A73B0;
extern M2C_UNK D_006A7500;
extern M2C_UNK D_006A75E0;
extern M2C_UNK D_006A76C0;
extern M2C_UNK *D_0072C928;
extern M2C_UNK *D_0072C978;
extern s8 D_0072C988;
extern M2C_UNK *D_0072C9A8;
extern s8 D_0072C9D8;
extern M2C_UNK *D_0072C9E8;
extern s8 D_0072CA18;
extern s8 D_0072CA58;
extern M2C_UNK *D_0072CA60;
extern s8 D_0072CA70;
extern M2C_UNK *D_0072CA78;
extern s8 D_0072CA90;
extern M2C_UNK *D_0072CB28;
extern M2C_UNK *D_0072CB58;
extern s8 D_0072CB78;
extern s8 D_0072CBC8;
extern s8 D_0072CBD0;
extern M2C_UNK *D_0072CBD8;

#ifdef VERSION_SCPS_15096
M2C_UNK **func_004A5650(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_0072CBD0 == 0) {
        D_0072CA78 = &D_006A7308;
        D_0072CBD0 = 1;
    }
    return &D_0072CA78;
}
#else
M2C_UNK **func_004A5650(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_0072CA58 == 0) {
        D_0072CBD8 = &D_006A6FF8;
        D_0072CA58 = 1;
    }
    return &D_0072CBD8;
}
#endif
