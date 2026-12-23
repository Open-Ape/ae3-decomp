#include "common.h"
#include "m2c_macros.h"

void State_waiting_for_inrange_onTouch(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x40) = 1;
}
