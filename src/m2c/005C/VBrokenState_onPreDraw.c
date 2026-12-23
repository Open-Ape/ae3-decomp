#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

s32 func_002460A0(s32 *, void *);
s32 *func_00268A50(void *);
void func_00378E4C(void *);

void VBrokenState_onPreDraw(void *self) {
    /* matching device: keep both halves of the zero key on the stack. */
    u128 slots[2];
    s32 isZero;
    u8 active;
    void *owner;
    void *source;

    active = 1;
    source = M2C_FIELD(self, void **, 0x14);
    if (M2C_FIELD(source, u8 *, 0xA78) == 0) {
        active = M2C_FIELD(source, u8 *, 0x694);
    }
    if (active != 0) {
        func_00378E4C(self + 0x48);
        owner = M2C_FIELD(self, void **, 0x14);
        if (M2C_FIELD(owner, u8 *, 0x5C4) == 0) {
            slots[0] = 0;
            slots[1] = 0;
            isZero = 0;
            if (EQ128_ZERO((s128) M2C_FIELD(owner, s128 *, 0x1C0)) != 0) {
                isZero = EQ128_ZERO((s128) M2C_FIELD(owner, s128 *, 0x1D0)) != 0;
            }
            if ((isZero ^ 1) != 0) {
                func_002460A0(func_00268A50(M2C_FIELD(owner, void **, 0x540)), owner);
            }
        }
    }
}
