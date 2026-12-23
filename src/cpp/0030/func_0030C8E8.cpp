#include "common.h"

struct UnkHolder0030C8E8 {
    u8 *unk0;
};

extern "C" s32 func_0036D6F4(void *, void *);

extern "C" s32 func_0030C8E8(UnkHolder0030C8E8* h, void *arg1)
{
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = func_0036D6F4(h->unk0 + 0x1C, arg1);
    return value;
}
