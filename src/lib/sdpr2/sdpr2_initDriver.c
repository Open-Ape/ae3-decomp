#include "common.h"

s32 Sdpr2Driver_Sg2Sep_init();
extern s32 (*D_0069C0B8)(s32, s32);
extern s32 (**D_00746DF8)(s32, s32, s32, s32);

s32 sdpr2_initDriver(s32 arg0) {
    if (Sdpr2Driver_Sg2Sep_init(arg0) == -1) {
        return Sdpr2Driver_Sg2Sep_init(arg0);
    }
    return 0;
}
