#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005CADF0();       /* extern */

void func_00372360(void **arg0, s32 value) {
    void *vector = *arg0;
    s32 *end = M2C_FIELD(vector, s32 **, 4);
    if (end != M2C_FIELD(vector, s32 **, 8)) {
        if (end) *end = value;
        M2C_FIELD(vector, s32 **, 4) = end + 1;
    } else {
        func_005CADF0(vector, end, &value);
    }
}
