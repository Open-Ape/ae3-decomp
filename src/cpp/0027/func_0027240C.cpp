#include "common.h"

struct UnkHolder0027240C {
    u8 *unk0;
};

extern "C" u8 func_0036D6F4(void *, void *);

extern "C" s32 func_0027240C(UnkHolder0027240C* h, void *arg1)
{
    return func_0036D6F4(h->unk0 + 0x4, arg1);
}
