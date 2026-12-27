#include "common.h"
#include "m2c_macros.h"

M2C_UNK textSystem_create();

/* Sets up the text system; nothing calls it, because the start of the game uses the other function directly. */
void textSystem_callCreate(void) {
    textSystem_create();
}
