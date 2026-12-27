#include "common.h"
#include "m2c_macros.h"

s128 *operator_new();

/* Makes the part "Car" with an empty list of touched range switches; the copy for derived classes, which nothing calls. */
void CarInterface_construct_base(s128 **arg0) {
    u8 localArea[0x10];
    s128 **var_s0;
    s128 *temp_v0;

    var_s0 = arg0;
    temp_v0 = operator_new(0xC);
    *var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    return;
}
