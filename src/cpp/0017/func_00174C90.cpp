#include "common.h"

struct S_174C90 {
    u8 pad[8];
    u8 *unk8;
};

extern "C" u8 func_0019A388(void *arg);

extern "C" s32 func_00174C90(S_174C90 *self)
{
    return func_0019A388(self->unk8 + 0x8B0);
}
