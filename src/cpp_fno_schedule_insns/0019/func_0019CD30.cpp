/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

struct Callback {
    void *vtable;
    void *owner;
};
extern "C" {
extern u8 D_006AB6F8[];
void func_002771C4(void *, const Callback &);
}

extern "C" s32 func_0019CD30(u8 *self)
{
    Callback callback;
    /* matching device: schedule callback initialization after frame allocation */
    asm("" : "+m"(callback));
    callback.owner = self;
    callback.vtable = D_006AB6F8;
    func_002771C4(*(void **)(self + 0x1C), callback);
    return 0;
}
