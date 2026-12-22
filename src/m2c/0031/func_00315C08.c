#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK func_0041A3B0(s32 *);                       /* extern */

void func_00315C08(s32 **arg0) {
    s32 *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_t7, void **, 8), s8 *, 0xA1) = 1;
        func_0041A3B0(temp_t7);
    }
}
