#include "common.h"
#include "m2c_macros.h"

void *func_00627718(void *, void *);

void *func_001EF6C8(void *arg0, void *arg1) {
    return func_00627718(M2C_FIELD(arg0, s32 *, 8) + 8, arg1);
}
