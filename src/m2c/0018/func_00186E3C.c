#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
void func_00186E5C();                     /* static */

void func_00186E3C(void *arg0, s32 arg1, s128 *arg2) {
    M2C_FIELD(arg0, s32 *, 0x10) = arg1;
    *(s128 *)arg0 = *arg2;
    func_00186E5C(arg0);
}
