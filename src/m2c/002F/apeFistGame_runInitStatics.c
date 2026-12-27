#include "common.h"
#include "m2c_macros.h"

M2C_UNK apeFistGame_initStatics(M2C_UNK, M2C_UNK);

/* Called once at program start; fills the tables of arenas, story scenes and replay cameras of Ape Fist. */
void apeFistGame_runInitStatics(void) {
    apeFistGame_initStatics(1, 0xFFFF);
}
