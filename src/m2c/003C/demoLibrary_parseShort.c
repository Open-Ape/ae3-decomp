#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Reads a decimal number from an argument of the demo launcher and stores it in 16 bits. */
void demoLibrary_parseShort(s32 arg0, s16 *arg1) {
    *arg1 = demoLibrary_parseInt(arg0);
}
