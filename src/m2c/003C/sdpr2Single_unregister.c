#include "common.h"
#include "m2c_macros.h"

M2C_UNK sdpr2_unregisterModule(M2C_UNK);
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Takes the playing module with one voice per sound out of the SDPR2 library; nothing in the game calls it. */
void sdpr2Single_unregister(void) {
    sdpr2_unregisterModule(1);
}
