#include "common.h"
#include "m2c_macros.h"

M2C_UNK textFiles_initStatics(M2C_UNK, M2C_UNK);

/* Run at the start of the program to make the list of fortune text names. */
void textFiles_runInitStatics(void) {
    textFiles_initStatics(1, 0xFFFF);
}
