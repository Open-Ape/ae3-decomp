#include "common.h"
#include "m2c_macros.h"

M2C_UNK SnapWatch_update(s32);

/* Reads the current place and direction of the mark that the cursed monkey is fixed to, once per frame. */
void monkey_CursedProcess_interact(s32 arg0) {
    SnapWatch_update(arg0 + 0x10);
}
