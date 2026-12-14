#include "common.h"
extern "C" {
extern void *func_0041B800(s32);
extern s32 func_00361AD4(void *);
extern s32 func_0035FE34(void *);
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 *func_00360E50(s32 arg0, s32 *arg1, u8 *arg2, u8 *arg3);
}

struct Result {
    s32 *p;
};

extern "C" Result func_003629B0(s32 *arg0, u8 *arg1, u8 *arg2)
{
    Result r;

    if (D_006B3EB0 == 0) {
        void *p = func_0041B800(0x34);
        func_00361AD4(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        func_0035FE34(D_006B3EB0);
    }
    r.p = func_00360E50((s32)D_006B3EB0, arg0, arg1, arg2);
    return r;
}
