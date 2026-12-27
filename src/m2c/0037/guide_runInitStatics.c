#include "common.h"
#include "m2c_macros.h"

M2C_UNK guide_initStatics(M2C_UNK, M2C_UNK);

/* Makes the static objects of the guides; called once when the program starts. */
void guide_runInitStatics(void) {
    guide_initStatics(1, 0xFFFF);
}
