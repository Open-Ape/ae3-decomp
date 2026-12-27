#include "common.h"
#include "m2c_macros.h"

M2C_UNK apeThrowTitle_initStatics(M2C_UNK, M2C_UNK);

/* Has the static table of the Ape Throw title filled once at the start of the program. */
void apeThrowTitle_runInitStatics(void) {
    apeThrowTitle_initStatics(1, 0xFFFF);
}
