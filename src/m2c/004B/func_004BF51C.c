#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004AD5BC();                            /* extern */
M2C_UNK func_004AE184();                            /* extern */
M2C_UNK func_004AEE10();                            /* extern */
extern M2C_UNK D_006A8BB8;
extern M2C_UNK D_006A8C10;
extern M2C_UNK D_006A8D18;
extern M2C_UNK D_006A8D70;
extern M2C_UNK D_006A8E78;
extern M2C_UNK D_006A8F58;
extern M2C_UNK D_006A9008;
extern M2C_UNK D_006A95E0;
extern M2C_UNK D_006A9740;
extern M2C_UNK D_006A97E0;
extern M2C_UNK D_006A9948;
extern M2C_UNK D_006A9C98;
extern M2C_UNK D_006A9CE0;
extern M2C_UNK D_006AA408;
extern M2C_UNK D_006AA450;
extern M2C_UNK D_006AA498;
extern M2C_UNK D_006AA4F0;
extern s8 D_0072CC10;
extern s8 D_0072CC30;
extern s8 D_0072CC48;
extern M2C_UNK *D_0072CCF8;
extern M2C_UNK *D_0072CD10;
extern M2C_UNK *D_0072CDB0;
extern M2C_UNK *D_0072CDB8;
extern s8 D_0072CE50;
extern M2C_UNK *D_0072CE58;
extern s8 D_0072CE78;
extern M2C_UNK *D_0072CEA0;
extern M2C_UNK *D_0072CEB0;
extern s8 D_0072CEC0;
extern s8 D_0072CEF0;
extern s8 D_0072CF20;
extern s8 D_0072CF28;
extern s8 D_0072CF80;
extern M2C_UNK *D_0072CF90;
extern s8 D_0072CFF0;
extern s8 D_0072D018;
extern M2C_UNK *D_0072D020;
extern M2C_UNK *D_0072D030;
extern s8 D_0072D088;
extern M2C_UNK *D_0072D0B8;
extern s8 D_0072D100;
extern s8 D_0072D128;
extern s8 D_0072D170;
extern M2C_UNK *D_0072D1D8;
extern M2C_UNK *D_0072D250;
extern M2C_UNK *D_0072D298;
extern M2C_UNK *D_0072D2C8;
extern M2C_UNK *D_0072D2D0;
extern s8 D_0072D370;
extern M2C_UNK *D_0072D388;

#ifdef VERSION_SCPS_15096
extern s8 D_0072CC40;
extern M2C_UNK *D_0072CF98;
extern M2C_UNK D_006A9EE0;
M2C_UNK **func_004BF51C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_0072CC40 == 0) {
        D_0072CF98 = &D_006A9EE0;
        D_0072CC40 = 1;
    }
    return &D_0072CF98;
}
#else
M2C_UNK **func_004BF51C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_0072D370 == 0) {
        D_0072CDB8 = &D_006A97E0;
        D_0072D370 = 1;
    }
    return &D_0072CDB8;
}
#endif
