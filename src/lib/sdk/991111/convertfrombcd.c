#include "common.h"
#include "m2c_macros.h"

u8 frombcd(u8);

void convertfrombcd(void *arg0) {
    M2C_FIELD(arg0, u8 *, 7) = frombcd(M2C_FIELD(arg0, u8 *, 7));
    M2C_FIELD(arg0, u8 *, 6) = frombcd(M2C_FIELD(arg0, u8 *, 6));
    M2C_FIELD(arg0, u8 *, 5) = frombcd(M2C_FIELD(arg0, u8 *, 5));
    M2C_FIELD(arg0, u8 *, 3) = frombcd(M2C_FIELD(arg0, u8 *, 3));
    M2C_FIELD(arg0, u8 *, 2) = frombcd(M2C_FIELD(arg0, u8 *, 2));
    M2C_FIELD(arg0, u8 *, 1) = frombcd(M2C_FIELD(arg0, u8 *, 1));
}
