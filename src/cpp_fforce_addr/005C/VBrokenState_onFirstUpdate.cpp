/* matching device: -fforce-addr keeps the name and sound addresses in registers. */
#include "common.h"
#include "mmi.h"
#include "m2c_macros.h"

struct Name {
    s128 a, b;
    int nonempty() const
    {
        bool empty = EQ128_ZERO(a) && EQ128_ZERO(b);
        return !empty;
    }
};

extern "C" void func_0023C3D8(s32, s32);
extern "C" void func_0023C898(void *, f32);
extern "C" s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);

extern "C" void VBrokenState_onFirstUpdate(void *self)
{
    /* matching device: keep both stores of the zero name. */
    volatile Name zero;
    Name copy;

    /* matching device: read the owner between the two quadword stores. */
    zero.a = 0;
    void *owner = M2C_FIELD(self, void *volatile *, 0x14);
    zero.b = 0;

    if (M2C_FIELD(owner, Name *, 0x1C0).nonempty()) {
        copy = M2C_FIELD(owner, Name *, 0x1C0);
        func_0023C3D8(M2C_FIELD(M2C_FIELD(owner, void **, 0x540), s32 *, 0xFC), (s32)&copy);
        void *other = M2C_FIELD(self, void **, 0x14);
        M2C_FIELD(owner, Name *, 0x60) = copy;
        func_0023C898(M2C_FIELD(M2C_FIELD(other, void **, 0x540), void **, 0xFC), 0.0f);
        M2C_FIELD(other, f32 *, 0x80) = 0.0f;
    }

    void *otherOwner = M2C_FIELD(self, void **, 0x14);
    Name *sound = (Name *)((u8 *)otherOwner + 0x460);
    if (sound->nonempty())
        func_0036252C(sound, M2C_FIELD(otherOwner, s128 *, 0x30), 64, 64, 0, 0, 0, 1.0f);
}
