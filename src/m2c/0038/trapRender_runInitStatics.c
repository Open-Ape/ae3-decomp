#include "common.h"
#include "m2c_macros.h"

M2C_UNK trapRender_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the start-up list for the static objects of the drawing of ropes; called once before the game begins. */
void trapRender_runInitStatics(void) {
    trapRender_initStatics(1, 0xFFFF);
}
