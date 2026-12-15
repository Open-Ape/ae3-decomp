/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

struct Callback {
    void *vtable;
    void *owner;
};
extern "C" {
extern u8 D_006AC8E0[];
void func_002771C4(void *, const Callback &);
}

extern "C" s32 func_001B1374(u8 *self)
{
    Callback callback;
    /* matching device: schedule callback initialization after frame allocation */
    asm("" : "+m"(callback));
    callback.owner = self;
    callback.vtable = D_006AC8E0;
    func_002771C4(*(void **)(self + 0x24), callback);
    return 0;
}
