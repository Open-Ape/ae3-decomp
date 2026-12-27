#include "common.h"
#include "m2c_macros.h"

M2C_UNK guide_initStatics(M2C_UNK, M2C_UNK);

/* Destroys the static objects of the guides; called once when the program ends. */
void guide_destroyStatics(void) {
    guide_initStatics(0, 0xFFFF);
}
