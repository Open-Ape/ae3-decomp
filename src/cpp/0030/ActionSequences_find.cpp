#include "common.h"

struct UnkHolder0030C8E8 {
    u8 *unk0;
};

extern "C" s32 NameMap_find(void *, void *);

extern "C" s32 ActionSequences_find(UnkHolder0030C8E8* h, void *arg1)
{
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = NameMap_find(h->unk0 + 0x1C, arg1);
    return value;
}
