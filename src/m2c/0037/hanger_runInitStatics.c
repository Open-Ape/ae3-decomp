#include "common.h"
#include "m2c_macros.h"

M2C_UNK hanger_initStatics(M2C_UNK, M2C_UNK);

/* Makes the static objects of the things to hang on; called once when the program starts. */
void hanger_runInitStatics(void) {
    hanger_initStatics(1, 0xFFFF);
}
