#include "common.h"
#include "m2c_macros.h"

M2C_UNK puppetFile_initStatics(M2C_UNK, M2C_UNK);

void puppetFile_runInitStatics(void) {
    puppetFile_initStatics(1, 0xFFFF);
}
