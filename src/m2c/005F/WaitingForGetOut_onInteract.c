#include "common.h"
#include "game/objects/WaitingForGetOut.h"
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct();

void WaitingForGetOut_onInteract(WaitingForGetOut *self) {
    u8 sp[0x10];
    u8 temp_t6;

    s32 handle = (s32)self->owner;
    FoundObjects_constructInSphere(sp, self->position, 200.0f, (void *)handle, 1);
    temp_t6 = self->hold;
    if (temp_t6 == 0) {
        if ((*(s32 *)(sp + 4)) > 0) {
            self->hold = 1U;
        } else {
            self->hold = 0U;
        }
    } else if ((temp_t6 == 1) && ((*(s32 *)(sp + 4)) == 0)) {
        self->hold = 0U;
    }
    EntityHitList_destruct(sp);
}
