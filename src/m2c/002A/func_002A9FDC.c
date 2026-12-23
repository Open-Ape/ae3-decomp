#include "common.h"
#include "m2c_macros.h"

void *func_0029157C();
M2C_UNK func_002AA01C(s32);
M2C_UNK func_002AB40C(s32);

void func_002A9FDC(s32 arg0) {
    if (M2C_FIELD(func_0029157C(), u8 *, 2) != 0) {
        func_002AA01C(arg0);
        return;
    }
    func_002AB40C(arg0);
}
