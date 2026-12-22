#include "common.h"

struct UnkHolder0030C8E8 {
    u8 *unk0;
};

extern "C" u8 func_0036D6F4(void *, void *);

extern "C" s32 func_0030C8E8(UnkHolder0030C8E8* h, void *arg1)
{
    return func_0036D6F4(h->unk0 + 0x1C, arg1);
}
