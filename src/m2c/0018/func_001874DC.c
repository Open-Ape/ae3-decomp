#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
void func_001874FC();                     /* static */

void func_001874DC(void *arg0, s32 arg1, s128 *arg2) {
    M2C_FIELD(arg0, s32 *, 0x10) = arg1;
    *(s128 *)arg0 = *arg2;
    func_001874FC(arg0);
}
