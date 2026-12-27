#include "common.h"
#include "m2c_macros.h"

M2C_UNK sh_free();
M2C_UNK sh_assertValid();

/* Frees a sound effect sequence and makes its handle invalid. */
void Sg2Sep_free(s32 arg0) {
    sh_assertValid(arg0);
    sh_free(arg0);
}
