#include "common.h"

extern s32 D_00319F04;
extern s32 func_00319DFC__0031A110 __asm__("func_00319DFC");
extern s32 func_00319E04__0031A110 __asm__("func_00319E04");
extern s32 func_00319E0C;
extern s32 func_00319F0C__0031A110 __asm__("func_00319F0C");
extern "C" s32 func_00408E10(s32);
extern "C" s32 func_00408EE8(s32, s32, void *, s32);
extern "C" s32 func_0040D368(s32, s32, s32, void *, s32);

extern "C" void func_0031A110(s32 arg0) {
    s32 temp_16;

#ifdef VERSION_SCPS_15096
    temp_16 = arg0 + 0x80;
#else
    temp_16 = arg0 + 0x190;
#endif
    func_00408E10(temp_16);
    func_0040D368(temp_16, 0, 0, &func_00319DFC__0031A110, 0);
    func_0040D368(temp_16, 2, 0, &func_00319E04__0031A110, 0);
    func_00408EE8(temp_16, 1, &func_00319E0C, 0);
    func_00408EE8(temp_16, 4, &D_00319F04, 0);
    func_00408EE8(temp_16, 0, &func_00319F0C__0031A110, 0);
}
