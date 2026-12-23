#include "common.h"

struct S_174C90 {
    u8 pad[8];
    u8 *unk8;
};

extern "C" void func_0019A388(void *arg);

extern "C" void func_00174C90(S_174C90 *self)
{
    func_0019A388(self->unk8 + 0x8B0);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
