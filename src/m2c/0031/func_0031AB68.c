#include "common.h"
#include "m2c_macros.h"

s32 func_0028A31C();                             /* extern */
s32 func_0028A3D0();      /* extern */
s32 func_0031A9D8();                        /* extern */
void *func_0036EDAC();     /* extern */
M2C_UNK func_0042BDA0(); /* extern */
void func_0031A9EC(); /* static */
extern M2C_UNK D_00709220;
extern M2C_UNK D_00709230;

#ifdef VERSION_SCPS_15096
/* The Japanese version has one initialize function with the whole code in it, and gives the picture its full height. */
void func_0031AB68(void **arg0, s32 arg1, s32 arg2, s8 *arg3) {
    s8 name[0x20];

    if (*arg0 == NULL) {
        *arg0 = func_0036EDAC(func_0031A9D8(arg1, arg2), "tim2 buffer", "void Tim2::initialize(int, int, const char*)");
        func_0031A9EC(*arg0, arg1, arg2);
        if (arg3 == NULL) {
            func_0042BDA0(name, sizeof(name), "tim2_%08x", *arg0);
            arg3 = name;
        }
        arg0[1] = func_0028A3D0(func_0028A31C(), arg3, *arg0, 0);
    }
}
#else
void func_0031AB68(void **arg0, s32 arg1, s32 arg2, s8 *arg3) {
    void *temp_v0;

    if (*arg0 == NULL) {
        temp_v0 = func_0036EDAC(func_0031A9D8(arg1, arg2), &D_00709220, &D_00709230);
        *arg0 = temp_v0;
        func_0031A9EC(temp_v0, arg1, arg2 - 2);
        func_0031AA50(arg0, arg3);
    }
}
#endif
