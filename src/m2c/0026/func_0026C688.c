#include "common.h"
#include "m2c_macros.h"

void func_001015D0(s32 *);
M2C_UNK func_00515E9C();           /* extern */

s32 func_0026C688(s32 **arg0) {
    s32 *b;

    func_00515E9C(arg0[0], arg0[1], 0);
    b = arg0[0];
    if (arg0[2] - b) {
        func_001015D0(b);
    }
}
