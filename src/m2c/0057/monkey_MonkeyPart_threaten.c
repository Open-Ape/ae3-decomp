#include "common.h"
#include "m2c_macros.h"

void monkey_MonkeyPart_threaten(void *arg0) {
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x60), s8 *, 0x50) = 1;
}
