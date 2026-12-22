#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038417C();                       /* extern */
M2C_UNK func_003841A8();                       /* extern */
s8 *func_0041B800();             /* extern */
void func_00617258(s8 *, void *);

typedef struct { s128 a; s128 b; } Blk32;
void func_0038424C(s8 **arg0, Blk32 *arg1, s32 arg2) {
    Blk32 sp0;
    u8 flag;
    s8 *temp_v0;

    sp0 = *arg1;
    flag = arg2;
    temp_v0 = (s8 *)func_0041B800(0x490);
    func_00617258(temp_v0, &sp0);
    *arg0 = temp_v0;
    func_00383E0C(arg0);
    func_003841A8(arg0);
    if (flag != 0) {
        func_0038417C(arg0);
    }
}
