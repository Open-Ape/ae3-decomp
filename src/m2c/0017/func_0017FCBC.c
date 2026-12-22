#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0017FCBC(void *arg0, s128 *arg1, s128 *arg2, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4, f32 fparg5) {
    M2C_FIELD(arg0, f32 *, 0xC) = fparg0;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) *arg1;
    M2C_FIELD(arg0, f32 *, 0x10) = fparg1;
    M2C_FIELD(arg0, f32 *, 0x40) = fparg2;
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) *arg2;
    M2C_FIELD(arg0, f32 *, 0x44) = fparg3;
    M2C_FIELD(arg0, f32 *, 0x48) = fparg4;
    M2C_FIELD(arg0, f32 *, 0x4C) = fparg5;
}
