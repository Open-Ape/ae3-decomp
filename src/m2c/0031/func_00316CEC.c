#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK **func_0041B800();           /* extern */
void func_0057A770(void *, s32, s32, s32);   /* extern */

void *func_00316CEC(s32 arg0, s32 arg1, s32 arg2) {
    void *p = func_0041B800(0xA0);
    func_0057A770(p, arg0, arg1, arg2);
    return p;
}
