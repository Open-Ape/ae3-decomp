#include "common.h"
#include "m2c_macros.h"

M2C_UNK personalPhone_initStatics(M2C_UNK, M2C_UNK);

/* Makes the constant names of the telephone file; called once when the program starts. */
void personalPhone_runInitStatics(void) {
    personalPhone_initStatics(1, 0xFFFF);
}
