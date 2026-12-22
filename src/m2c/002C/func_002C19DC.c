#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006F9C18;
extern M2C_UNK D_006F9C28;
extern M2C_UNK D_006F9C38;

void func_002C19DC(s32 arg0, void *arg1) {
    func_002C1998(arg1, arg0, &D_006F9C18, 0x14);
    func_002C1998(arg1 + 0x10, arg0, &D_006F9C28, 0x14);
    func_002C1998(arg1 + 0x20, arg0, &D_006F9C38, 0x14);
}
