#include "common.h"
#include "m2c_macros.h"

void func_002C5EB0(void *arg0, void *arg1) {
    M2C_FIELD(arg1, void **, 8) = (void *) M2C_FIELD(arg0, void **, 8);
    M2C_FIELD(arg0, void **, 8) = arg1;
}
