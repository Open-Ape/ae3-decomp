#include "common.h"
#include "m2c_macros.h"

void func_003A0028(s128 *arg0) {
    s128 temp_t7;

    temp_t7 = 0;
    M2C_FIELD(arg0, s128 *, 0xE0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0xF0) = temp_t7;
}
