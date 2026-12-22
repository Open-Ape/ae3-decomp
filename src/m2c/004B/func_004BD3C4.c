#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004AE184();                            /* extern */
M2C_UNK func_004AEE10();                            /* extern */
M2C_UNK func_004B6434();                            /* extern */
extern M2C_UNK D_006A8BB8;
extern M2C_UNK D_006A8C10;
extern M2C_UNK D_006A8D18;
extern M2C_UNK D_006A8D70;
extern M2C_UNK D_006A8F58;
extern M2C_UNK D_006A9008;
extern M2C_UNK D_006A95E0;
extern M2C_UNK D_006A9690;
extern M2C_UNK D_006A9740;
extern M2C_UNK D_006A9828;
extern M2C_UNK D_006A9948;
extern M2C_UNK D_006A99A0;
extern M2C_UNK D_006A99E0;
extern M2C_UNK D_006A9A20;
extern M2C_UNK D_006A9D28;
extern M2C_UNK D_006A9EE0;
extern s8 D_0072CC10;
extern s8 D_0072CC30;
extern s8 D_0072CC40;
extern s8 D_0072CC48;
extern s8 D_0072CC58;
extern M2C_UNK *D_0072CCF8;
extern M2C_UNK *D_0072CD10;
extern M2C_UNK *D_0072CD38;
extern s8 D_0072CD80;
extern M2C_UNK *D_0072CDB0;
extern M2C_UNK *D_0072CE28;
extern M2C_UNK *D_0072CE58;
extern s8 D_0072CE78;
extern s8 D_0072CE98;
extern M2C_UNK *D_0072CEA0;
extern s8 D_0072CEC0;
extern s8 D_0072CEF0;
extern s8 D_0072CF20;
extern s8 D_0072CF80;
extern M2C_UNK *D_0072CF90;
extern M2C_UNK *D_0072CF98;
extern M2C_UNK *D_0072CFC0;
extern s8 D_0072CFE0;
extern M2C_UNK *D_0072D030;
extern M2C_UNK *D_0072D040;
extern s8 D_0072D058;
extern s8 D_0072D088;
extern M2C_UNK *D_0072D0D8;
extern M2C_UNK *D_0072D1D8;
extern M2C_UNK *D_0072D1E0;
extern s8 D_0072D2A0;
extern M2C_UNK *D_0072D2C8;

#ifdef VERSION_SCPS_15096
extern s8 D_JP_00709888;
extern M2C_UNK *D_JP_00709DC0;
extern M2C_UNK D_JP_00688820;
M2C_UNK **func_004BD3C4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_JP_00709888 == 0) {
        D_JP_00709DC0 = &D_JP_00688820;
        D_JP_00709888 = 1;
    }
    return &D_JP_00709DC0;
}
#else
M2C_UNK **func_004BD3C4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_0072CC40 == 0) {
        D_0072CF98 = &D_006A9EE0;
        D_0072CC40 = 1;
    }
    return &D_0072CF98;
}
#endif
