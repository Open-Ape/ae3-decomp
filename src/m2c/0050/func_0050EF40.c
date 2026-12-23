#include "common.h"
#include "m2c_macros.h"

s32 func_003A7860(void *);

s32 func_0050EF40(void *arg0) {
    return func_003A7860(M2C_FIELD(arg0, void **, 4));
}
