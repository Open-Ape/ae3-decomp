#include "common.h"
#include "m2c_macros.h"

u8 func_003C4DB0(u8);                               /* extern */

void func_003C4E68(void *arg0) {
    M2C_FIELD(arg0, u8 *, 7) = func_003C4DB0(M2C_FIELD(arg0, u8 *, 7));
    M2C_FIELD(arg0, u8 *, 6) = func_003C4DB0(M2C_FIELD(arg0, u8 *, 6));
    M2C_FIELD(arg0, u8 *, 5) = func_003C4DB0(M2C_FIELD(arg0, u8 *, 5));
    M2C_FIELD(arg0, u8 *, 3) = func_003C4DB0(M2C_FIELD(arg0, u8 *, 3));
    M2C_FIELD(arg0, u8 *, 2) = func_003C4DB0(M2C_FIELD(arg0, u8 *, 2));
    M2C_FIELD(arg0, u8 *, 1) = func_003C4DB0(M2C_FIELD(arg0, u8 *, 1));
}
