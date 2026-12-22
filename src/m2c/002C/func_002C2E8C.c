#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C2B10(); /* extern */
extern M2C_UNK D_006F9FC0;
extern M2C_UNK D_006F9FC8;
extern M2C_UNK D_006F9FD0;
extern M2C_UNK D_006F9FD8;
extern M2C_UNK D_006F9FE0;
extern M2C_UNK D_006F9FE8;

void func_002C2E8C(s32 arg0, void *arg1) {
    func_002C2B10(arg1, arg0, &D_006F9FC0, 2);
    func_002C2B10(arg1 + 0x10, arg0, &D_006F9FC8, 2);
    func_002C2B10(arg1 + 0x20, arg0, &D_006F9FD0, 2);
    func_002C2B10(arg1 + 0x30, arg0, &D_006F9FD8, 2);
    func_002C2B10(arg1 + 0x40, arg0, &D_006F9FE0, 2);
    func_002C2B10(arg1 + 0x50, arg0, &D_006F9FE8, 1);
}
