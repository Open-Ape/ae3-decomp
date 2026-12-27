#include "common.h"
#include "m2c_macros.h"

M2C_UNK setScreen_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the start-up list that sets up the static data of the set screen. */
void setScreen_runInitStatics(void) {
    setScreen_initStatics(1, 0xFFFF);
}
