#include "common.h"
#include "m2c_macros.h"

M2C_UNK pictureShow_initStatics(M2C_UNK, M2C_UNK);

/* Requests destruction of both picture decoders at program shutdown. */
void pictureShow_destroyStatics(void) {
    pictureShow_initStatics(0, 0xFFFF);
}
