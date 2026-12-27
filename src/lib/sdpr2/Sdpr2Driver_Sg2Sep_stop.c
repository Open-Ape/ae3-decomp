#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Sep_stop();
M2C_UNK Sg2Sep_stopAtOnce();
extern s32 (*D_0069C0B8)(s32, s32);
extern s32 (**D_00746DF8)(s32, s32, s32, s32);

void Sdpr2Driver_Sg2Sep_stop(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        Sg2Sep_stopAtOnce(arg0);
        return;
    }
    Sg2Sep_stop(arg0);
}
