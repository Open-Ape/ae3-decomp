#include "common.h"
#include "m2c_macros.h"

M2C_UNK apeFistTitle_initStatics(M2C_UNK, M2C_UNK);

/* Called once at program start; fills the table of menu line shifts for the Ape Fist title. */
void apeFistTitle_runInitStatics(void) {
    apeFistTitle_initStatics(1, 0xFFFF);
}
