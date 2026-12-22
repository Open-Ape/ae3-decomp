#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD668;
extern M2C_UNK D_006FD678;
extern M2C_UNK D_006FD688;

void func_002D9084(s32 arg0, void *arg1) {
    func_002D9040(arg1, arg0, &D_006FD668, 0x14);
    func_002D9040(arg1 + 0x10, arg0, &D_006FD678, 0x14);
    func_002D9040(arg1 + 0x20, arg0, &D_006FD688, 0x14);
}
