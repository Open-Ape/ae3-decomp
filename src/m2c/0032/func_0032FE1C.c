#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */

void func_00593C60(void *, s32);
void *func_0032FE1C(s32 arg0) {
#ifdef VERSION_SCPS_15096
    void *p = func_0041B800(0xA0);
#else
    void *p = func_0041B800(0xB0);
#endif
    func_00593C60(p, arg0);
    return p;
}
