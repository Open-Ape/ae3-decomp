#include "common.h"
#include "m2c_macros.h"

s32 func_00271764();                            /* extern */
s8 func_003713F8();                      /* extern */
void *func_0041B800(s32);           /* extern */
void func_005DC7BC(void *, void *);              /* extern */

void *func_00377364(void *arg0) {
    void *p;
    if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
        M2C_FIELD(arg0, s8 *, 0x61) = func_003713F8(func_00271764(), arg0);
    }
    p = func_0041B800(0x200);
    func_005DC7BC(p, arg0);
    return p;
}
