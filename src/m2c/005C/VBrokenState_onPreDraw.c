#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

s32 ModelCollision_submit(s32 *, void *);
s32 *Model_getCollision(void *);
void EntityOwnedEffectList_draw(void *);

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
        EntityOwnedEffectList_draw(self + 0x48);
        owner = M2C_FIELD(self, void **, 0x14);
        if (M2C_FIELD(owner, u8 *, 0x5C4) == 0) {
            slots[0] = 0;
            slots[1] = 0;
            isZero = 0;
            if (emptyName(M2C_FIELD(owner, s128 *, 0x1C0))) {
                isZero = emptyName(M2C_FIELD(owner, s128 *, 0x1D0)) != 0;
            }
            if ((isZero ^ 1) != 0) {
                ModelCollision_submit(Model_getCollision(M2C_FIELD(owner, void **, 0x540)), owner);
            }
        }
    }
}
