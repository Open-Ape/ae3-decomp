#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s128 **func_0042D528(); /* extern */
extern M2C_UNK D_007008C0;

void func_00550884(void *arg0, s128 **arg1) {
    s128 **var_s0;
    void *var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    if (func_0042D528(var_s0, &D_007008C0) != NULL) {
        M2C_FIELD(var_s1, s128 *, 0x10) = (s128) M2C_FIELD(var_s0, s128 *, 0x20);
        M2C_FIELD(var_s1, s8 *, 0x30) = 1;
        M2C_FIELD(var_s1, s128 *, 0x20) = (s128) M2C_FIELD(var_s0, s128 *, 0x40);
    }
}
