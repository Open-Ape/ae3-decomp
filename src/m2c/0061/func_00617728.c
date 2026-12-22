#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00385368();              /* extern */
M2C_UNK *func_003E5C70();         /* extern */

s32 func_003E58F0(void *, s32);
s32 func_003E5C20(void *, s32);
s32 func_00617728(s32 arg0, void *arg1) {
    void *s2;
    s32 s1;

    s2 = func_003E5C70(arg1, 1);
    s1 = 1;
    if (func_003E58F0(arg1, 2) == 1) {
        s1 = func_003E5C20(arg1, 2) != 0;
    }
    func_00385368(s2, s1);
    return 0;
}
