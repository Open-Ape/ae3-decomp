#include "common.h"
#include "m2c_macros.h"

M2C_UNK apeFistCharacter_initStatics(M2C_UNK, M2C_UNK);

/* Called once at program start; fills the motion tables of the Ape Fist fighters. */
void apeFistCharacter_runInitStatics(void) {
    apeFistCharacter_initStatics(1, 0xFFFF);
}
