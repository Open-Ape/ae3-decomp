#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(s32, M2C_UNK *, s32);
extern M2C_UNK D_006C6588;

/* Writes the number of this line as text, to be shown behind its caption. */
s32 DebugMenuItemInt_getValue(void *arg0, s32 arg1) {
    sprintf(arg1, &D_006C6588, *M2C_FIELD(arg0, s32 **, 8));
    return arg1;
}
