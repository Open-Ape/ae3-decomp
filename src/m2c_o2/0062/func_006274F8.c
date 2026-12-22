#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
extern M2C_UNK D_00729068;

void *func_006274F8(void **arg0, u32 arg1) {
    if (arg1 >= (u32) M2C_FIELD(*arg0, u32 *, -0xC)) {
        func_004159F8(&D_00729068);
    }
    func_00626C88(arg0);
    return *arg0 + arg1;
}
