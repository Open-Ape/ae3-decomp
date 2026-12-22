#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD368;
extern M2C_UNK D_006FD370;

void func_002D66CC(s32 arg0, void *arg1) {
    func_002D662C(arg1, arg0, &D_006FD368, 0x10E);
    func_002D662C(arg1 + 0x10, arg0, &D_006FD370, 0x10E);
}
