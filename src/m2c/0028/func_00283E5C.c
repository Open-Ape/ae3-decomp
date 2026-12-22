#include "common.h"

extern void *D_00649DC0;
extern s32 func_0051E60C(void *p);
extern s32 func_0051E4EC(void *p);

void func_00283E5C(void)
{
    void *p = D_00649DC0;
#ifdef VERSION_SCPS_15096
    u64 v = *(u64 *)((u8 *)p + 0x360);
#else
    u64 v = *(u64 *)((u8 *)p + 0x370);
#endif
    if (v != 0 && (u8)(v & 1)) {
        func_0051E60C(p);
        return;
    }
    func_0051E4EC(D_00649DC0);
}
