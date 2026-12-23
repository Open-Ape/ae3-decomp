#include "common.h"
#include "m2c_macros.h"

int func_003A78F8(u8 *, const char *);

int func_0050EF58(void *arg0, const char *arg1) {
    return func_003A78F8(M2C_FIELD(arg0, u8 **, 4), arg1);
}
