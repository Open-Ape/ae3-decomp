#include "common.h"
#include "m2c_macros.h"

M2C_UNK vehicle_initStatics(M2C_UNK, M2C_UNK);

/* Starts the setup of the fixed objects of the vehicle file when the program starts. */
void vehicle_runInitStatics(void) {
    vehicle_initStatics(1, 0xFFFF);
}
