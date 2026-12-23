#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_004B585C(void);

M2C_UNK **func_004BBD9C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    return func_004B585C();
}
