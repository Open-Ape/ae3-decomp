#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026B3FC();                    /* extern */

#define func_0026B3FC_call ((void (*)(s32, s32, s32))func_0026B3FC)

void func_002767D8(void *arg0, s32 arg1, s32 arg2) {
    func_0026B3FC_call(M2C_FIELD(arg0, s32 *, 0x1C), arg1, arg2 & 0xFF);
}
