#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DE7A0(void *);                      /* extern */
M2C_UNK func_001DE98C(void *);                      /* extern */

void func_001DF35C(void **arg0) {
    void *temp_a0;

    temp_a0 = *arg0;
    if (M2C_FIELD(temp_a0, u8 *, 4) != 0) {
        func_001DE98C(temp_a0);
    }
    func_001DE7A0(*arg0);
}
