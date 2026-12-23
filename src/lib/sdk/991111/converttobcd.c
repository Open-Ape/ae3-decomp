#include "common.h"
#include "m2c_macros.h"

u8 tobcd(u8);

void converttobcd(void *arg0) {
    M2C_FIELD(arg0, u8 *, 7) = tobcd(M2C_FIELD(arg0, u8 *, 7));
    M2C_FIELD(arg0, u8 *, 6) = tobcd(M2C_FIELD(arg0, u8 *, 6));
    M2C_FIELD(arg0, u8 *, 5) = tobcd(M2C_FIELD(arg0, u8 *, 5));
    M2C_FIELD(arg0, u8 *, 3) = tobcd(M2C_FIELD(arg0, u8 *, 3));
    M2C_FIELD(arg0, u8 *, 2) = tobcd(M2C_FIELD(arg0, u8 *, 2));
    M2C_FIELD(arg0, u8 *, 1) = tobcd(M2C_FIELD(arg0, u8 *, 1));
}
