#include "common.h"
#include "m2c_macros.h"

void *func_00352868(void *);
s128 func_003528CC(void *);                         /* extern */

void func_00352944(void *arg0) {
    void *temp_v0;

    temp_v0 = func_00352868(arg0);
    if (temp_v0 != NULL) {
        M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
        M2C_FIELD(arg0, s128 *, 0x20) = func_003528CC(temp_v0);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
}
