#include "common.h"

s32 func_002716BC();                                /* extern */
s32 func_003713F8(s32, const void *);                 /* extern */

s32 func_00235824(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_002716BC();
    func_002357E0(sp, arg0);
    return func_003713F8(temp_s1, sp);
}
