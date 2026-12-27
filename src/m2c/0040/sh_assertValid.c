#include "common.h"
#include "m2c_macros.h"

s32 sh_isValid(s32);
extern M2C_UNK D_00727B80;

/* Makes sure that a handle of the sound library is valid and halts the program otherwise. */
void sh_assertValid(s32 arg0) {
    Sg2Mem_checkInit();
    if (sh_isValid(arg0) == 0) {
        sh_haltWithMessage(&D_00727B80);
    }
}
