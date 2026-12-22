#include "common.h"
#include "m2c_macros.h"

void *func_003513D0();                              /* extern */
void func_00351324(void *arg0, void *arg1);         /* static */

void func_00351398(void *arg0) {
    func_00351324(arg0, func_003513D0());
    M2C_FIELD(arg0, s8 *, 0x2A) = 1;
}
