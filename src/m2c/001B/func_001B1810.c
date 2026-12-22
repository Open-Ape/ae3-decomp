#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_001B1810(void *arg0, s128 *arg1, s128 *arg2) {
    M2C_FIELD(arg0, s128 *, 0) = (s128) *arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) *arg2;
}
