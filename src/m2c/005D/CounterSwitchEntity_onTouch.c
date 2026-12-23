#include "common.h"
#include "m2c_macros.h"

void CounterSwitchEntity_onTouch(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x78) = 1;
}
