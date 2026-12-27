#include "common.h"
#include "m2c_macros.h"

M2C_UNK stone_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the start-up list for the constants of the stones; called once before the game begins. */
void stone_runInitStatics(void) {
    stone_initStatics(1, 0xFFFF);
}
