#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00699DF0;

void func_00391084(s32 arg0, s128 *arg1) {
    s128 *d = (s128 *)&D_00699DF0;
    d[0] = arg1[0];
    d[1] = arg1[1];
    func_0038FECC();
}
