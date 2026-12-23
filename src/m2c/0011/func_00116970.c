#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

void (**func_00498AB8(M2C_UNK))();
void func_001169DC();

void func_00116970(s32 *arg0, s32 arg1) {
    s32 i;
    if (arg1 < D_006A59F8->frames) {
        for (i = 0; i < 4; i++) {
            func_001169DC(arg0, i, arg1);
        }
    }
}
