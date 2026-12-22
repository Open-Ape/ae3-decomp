#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_0017E274(void *arg0) {
    void (***temp_a0)(void *);
    void *var_s0;

    var_s0 = arg0;
    temp_a0 = M2C_FIELD(arg0, void (****)(void *), 0x30);
    (**temp_a0)(temp_a0);
    M2C_FIELD(var_s0, s128 *, 0x10) = (s128) M2C_FIELD(M2C_FIELD(var_s0, void **, 4), s128 *, 0x40);
    return 1;
}
