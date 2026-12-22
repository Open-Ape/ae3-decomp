#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006F9D08;
extern M2C_UNK D_006F9D10;
extern M2C_UNK D_006F9D18;

void func_002C1C28(s32 arg0, void *arg1) {
    func_002C1998(arg1, arg0, &D_006F9D08, 0xF);
    func_002C1998(arg1 + 0x10, arg0, &D_006F9D10, 0xF);
    func_002C1998(arg1 + 0x20, arg0, &D_006F9D18, 0xF);
}
