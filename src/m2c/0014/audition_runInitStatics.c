#include "common.h"
#include "m2c_macros.h"

M2C_UNK audition_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the start-up list that sets up the static data of the audition. */
void audition_runInitStatics(void) {
    audition_initStatics(1, 0xFFFF);
}
