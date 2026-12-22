#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
void *func_0028A31C(void);
void func_0028A7E8(void *, s32, s32);
M2C_UNK func_0036EDE8();                         /* extern */

void func_00319DB8(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    func_0028A7E8(func_0028A31C(), var_s0, 0);
    func_0036EDE8(var_s1);
    return;
}
