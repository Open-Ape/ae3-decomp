#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
void func_00521410(void *, s32, s32);  /* extern */
void func_0028A3D0(); /* static */
void func_0028A41C();                /* static */
extern M2C_UNK D_00650CA0;
extern M2C_UNK D_006EE6B0;

void func_0028A35C(M2C_UNK ***arg0, s32 arg1) {
    M2C_UNK **p = func_0041B800(0x28);
    func_00521410(p, arg1, 0x200);
    *arg0 = p;
    func_0028A41C(arg0);
#ifndef VERSION_SCPS_15096
    func_0028A3D0(arg0, &D_006EE6B0, &D_00650CA0, 1);
#endif
}
