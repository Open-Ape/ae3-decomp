#include "common.h"
#include "m2c_macros.h"

s32 func_0033F5BC(s32);
s32 func_00596680(void *);

s32 func_00596640(void *arg0) {
    s32 next = func_0033F5BC(M2C_FIELD(arg0, s32 *, 0x20));

    if (next == 0) {
        return func_00596680(arg0);
    }
    return next;
}
