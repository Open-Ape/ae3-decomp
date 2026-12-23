#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_006B46F8)(void *, M2C_UNK);

void ButtonEntity_onTouch(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x2B8) = 1;
}
