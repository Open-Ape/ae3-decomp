#include "common.h"
#include "m2c_macros.h"

M2C_UNK stationCamera_initStatics(M2C_UNK, M2C_UNK);

/* Start-up function of the file of the station cameras; what it calls is empty. */
void stationCamera_runInitStatics(void) {
    stationCamera_initStatics(1, 0xFFFF);
}
