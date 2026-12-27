#include "common.h"
#include "m2c_macros.h"

M2C_UNK rollerHandle_initStatics(M2C_UNK, M2C_UNK);

/* Sets the constant points of the roller handles at the start of the program. */
void rollerHandle_runInitStatics(void) {
    rollerHandle_initStatics(1, 0xFFFF);
}
