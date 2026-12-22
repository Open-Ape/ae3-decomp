#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00132734(void *);                      /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_0038D4FC(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

typedef struct {
    u8 pad[0x18];
#ifndef VERSION_SCPS_15096
    f32 time;
#endif
    s32 group;
} Timer;

void func_00132658(void *arg0) {
    Timer *timer = arg0;
    s32 temp_s0;

    func_0038D4FC(timer->group);
    temp_s0 = timer->group;
    if (temp_s0 != 0) {
        func_0038D4FC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_00132734(arg0);
    func_00288530(0xE);
}
