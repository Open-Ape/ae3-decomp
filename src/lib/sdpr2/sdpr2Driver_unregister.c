#include "common.h"
extern s32 D_00746DF8;
s32 sdpr2Driver_unregister(void)
{
    if (D_00746DF8 == 0) {
        return -1;
    }
    D_00746DF8 = 0;
    return 0;
}
