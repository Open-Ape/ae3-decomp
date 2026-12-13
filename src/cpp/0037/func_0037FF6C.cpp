#include "common.h"

struct UnkHolder0037FF6C {
    u8 *unk0;
};

extern "C" u8 func_0037A794(void* arg);

extern "C" s32 func_0037FF6C(UnkHolder0037FF6C* h)
{
    return func_0037A794(h->unk0 + 0x124);
}
