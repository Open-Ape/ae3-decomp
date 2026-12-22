#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8AB0;
extern M2C_UNK D_006A8AF0;
extern M2C_UNK D_006A8BB8;
extern M2C_UNK D_006A8F58;
extern M2C_UNK D_006A9008;
extern M2C_UNK D_006A9310;
extern M2C_UNK D_006A9350;
extern M2C_UNK D_006A9410;
extern M2C_UNK D_006A9450;
extern M2C_UNK D_006A9490;
extern M2C_UNK D_006A9948;
extern M2C_UNK D_006A9A60;
extern M2C_UNK D_006A9AF0;
extern M2C_UNK D_006A9B48;
extern M2C_UNK D_006A9BF8;
extern M2C_UNK D_006A9C98;
extern M2C_UNK D_006A9CE0;
extern M2C_UNK D_006AA2C0;
extern M2C_UNK D_006AA4F0;
extern M2C_UNK D_006AA548;
extern M2C_UNK D_006AA5A0;
extern M2C_UNK D_006AA5F8;
extern M2C_UNK D_006AA650;
extern M2C_UNK D_006AA6A8;
extern s8 D_0072C848;
extern s8 D_0072C8B8;
extern s8 D_0072C8D0;
extern s8 D_0072C908;
extern s8 D_0072C990;
extern s8 D_0072C9C8;
extern s8 D_0072CB98;
extern s8 D_0072CCA8;
extern s8 D_0072CCB8;
extern s8 D_0072CCC8;
extern s8 D_0072CCE0;
extern s8 D_0072CCF0;
extern M2C_UNK *D_0072CCF8;
extern M2C_UNK *D_0072CD10;
extern M2C_UNK *D_0072CD30;
extern M2C_UNK *D_0072CD78;
extern M2C_UNK *D_0072CDB0;
extern M2C_UNK *D_0072CE30;
extern M2C_UNK *D_0072CE48;
extern s8 D_0072CE50;
extern s8 D_0072CE68;
extern s8 D_0072CE78;
extern M2C_UNK *D_0072CEB0;
extern s8 D_0072CEC0;
extern M2C_UNK *D_0072CED0;
extern M2C_UNK *D_0072CEF8;
extern s8 D_0072CF20;
extern s8 D_0072CF80;
extern s8 D_0072CFC8;
extern M2C_UNK *D_0072CFD8;
extern M2C_UNK *D_0072D038;
extern s8 D_0072D100;
extern M2C_UNK *D_0072D108;
extern s8 D_0072D128;
extern M2C_UNK *D_0072D130;
extern M2C_UNK *D_0072D1A0;
extern M2C_UNK *D_0072D1B0;
extern M2C_UNK *D_0072D1D8;
extern s8 D_0072D1F8;
extern M2C_UNK *D_0072D220;
extern M2C_UNK *D_0072D250;
extern M2C_UNK *D_0072D258;
extern M2C_UNK *D_0072D2D0;
extern s8 D_0072D2E8;
extern M2C_UNK *D_0072D2F0;
extern M2C_UNK *D_0072D338;
extern M2C_UNK *D_0072D340;
extern s8 D_0072D368;

#ifdef VERSION_SCPS_15096
extern s8 D_JP_00709850;
extern M2C_UNK *D_JP_00709CB0;
extern M2C_UNK D_JP_00688878;
M2C_UNK **func_004BE558(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_JP_00709850 == 0) {
        D_JP_00709CB0 = &D_JP_00688878;
        D_JP_00709850 = 1;
    }
    return &D_JP_00709CB0;
}
#else
M2C_UNK **func_004BE558(void **arg0) {
    M2C_FIELD(*arg0, void (**)(), 4)();
    if (D_0072C848 == 0) {
        D_0072D258 = &D_006A9AF0;
        D_0072C848 = 1;
    }
    return &D_0072D258;
}
#endif
