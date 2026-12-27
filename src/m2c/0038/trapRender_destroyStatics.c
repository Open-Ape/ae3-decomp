#include "common.h"
#include "m2c_macros.h"

M2C_UNK trapRender_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the list of destructors for the static objects of the drawing of ropes; called when the program ends. */
void trapRender_destroyStatics(void) {
    trapRender_initStatics(0, 0xFFFF);
}
