#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Slot {
    u8 active;
    u8 pad[11];
    s32 object;
    u8 tail[16];
};

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001E7708(void *, v4si);
}

extern "C" void func_0038BC28(Slot *slots, int index, v4si value)
{
    Slot *slot = (Slot *)((index << 5) + (s32)slots);
    if (slot->active && (func_0037052C(slot->object) & 0xFF))
        func_001E7708((void *)func_003704E8(slot->object), value);
}
