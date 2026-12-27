#include "common.h"
#include "m2c_macros.h"

M2C_UNK pictureShow_initStatics(M2C_UNK, M2C_UNK);

/* Requests construction of the two picture decoders at program startup. */
void pictureShow_runInitStatics(void) {
    pictureShow_initStatics(1, 0xFFFF);
}
