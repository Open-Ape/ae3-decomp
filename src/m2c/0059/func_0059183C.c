#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332B90();                         /* extern */
M2C_UNK func_0033A950();                    /* extern */
s32 func_0033A978();                             /* extern */

void func_0059183C(u8 *arg0, s32 arg1) {
    s32 v;
    u8 *q;
    s32 t;

    t = *(s32 *)(arg0 + 4);
    v = arg1 & 0xFF;
    q = arg0 + 0x80;
    func_0033A950(t, v);
    if (func_0033A978(q) != v) {
        func_0033A950(q, v);
        func_00332B90(q);
    }
}
