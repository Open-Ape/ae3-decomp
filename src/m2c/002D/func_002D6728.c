#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD380;
extern M2C_UNK D_006FD390;

void func_002D6728(s32 arg0, void *arg1) {
    func_002D662C(arg1, arg0, &D_006FD380, 0xB5);
    func_002D662C(arg1 + 0x10, arg0, &D_006FD390, 0xB5);
}
