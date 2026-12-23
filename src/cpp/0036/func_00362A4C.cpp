#include "common.h"
extern "C" {
extern void *func_0041B800(s32);
extern s32 func_00361AD4(void *);
extern s32 func_0035FE34(void *);
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
}

class Sound {
public:
    s32 BGM__LoadByExdb(const char *, bool, bool);
};

extern "C" s32 func_00362A4C(const char *name, bool flag)
{
    if (D_006B3EB0 == 0) {
        void *p = func_0041B800(0x34);
        func_00361AD4(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        func_0035FE34(D_006B3EB0);
    }
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = ((Sound *)D_006B3EB0)->BGM__LoadByExdb(name, flag, false);
    return value;
}
