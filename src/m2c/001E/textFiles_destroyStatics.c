#include "common.h"
#include "m2c_macros.h"

M2C_UNK textFiles_initStatics(M2C_UNK, M2C_UNK);

/* Run at the end of the program to destroy the list of fortune text names. */
void textFiles_destroyStatics(void) {
    textFiles_initStatics(0, 0xFFFF);
}
