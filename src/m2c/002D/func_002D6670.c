#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD348;
extern M2C_UNK D_006FD358;

void func_002D6670(s32 arg0, void *arg1) {
    func_002D662C(arg1, arg0, &D_006FD348, 1);
    func_002D662C(arg1 + 0x10, arg0, &D_006FD358, 1);
}
