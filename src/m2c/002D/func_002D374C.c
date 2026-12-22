#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD0B0;
extern M2C_UNK D_006FD0C0;
extern M2C_UNK D_006FD0D0;

void func_002D374C(s32 arg0, void *arg1) {
    func_002D3708(arg1, arg0, &D_006FD0B0, 0x14);
    func_002D3708(arg1 + 0x10, arg0, &D_006FD0C0, 0x14);
    func_002D3708(arg1 + 0x20, arg0, &D_006FD0D0, 0x14);
}
