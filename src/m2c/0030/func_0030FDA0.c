#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0030FDA0(void **arg0, s128 arg1, void *arg2) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s128 *, 0x20) = arg1;
    M2C_FIELD(temp_t6, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(temp_t6, s128 *, 0x40) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(temp_t6, s128 *, 0x50) = (s128) M2C_FIELD(arg2, s128 *, 0x20);
    M2C_FIELD(temp_t6, s128 *, 0x60) = (s128) M2C_FIELD(arg2, s128 *, 0x30);
}
