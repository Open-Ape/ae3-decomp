#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void EntityState_changeTo(void *, void *);
void WaitingForGetOut_construct(void *, s32);

void WaitingForComeInState_onUpdate(void *self)
{
    s32 *first;
    u32 index;
    s32 mode;
    void *owner = M2C_FIELD(self, void **, 0x14);
    void *object;
    /* matching device: stage the constructor receiver before the shared call. */
    register void *receiver asm("a0");

    if (M2C_FIELD(owner, u8 *, 0xF70)) {
        first = M2C_FIELD(owner, s32 **, 0x10AC);
        if (M2C_FIELD(owner, s32 **, 0x10B0) - first == 0)
            goto fallback;
        index = (u32)*first - 100;
        if (index < 4) {
            object = _Znwj(0x90);
            receiver = object;
            mode = index;
construct:
            WaitingForGetOut_construct(receiver, mode);
            EntityState_changeTo(self, object);
            /* matching device: retain the allocated pointer through registration. */
            __asm__ volatile("" : : "r"(object));
        } else {
fallback:
            if ((M2C_FIELD(owner, s32 **, 0x10BC) - M2C_FIELD(owner, s32 **, 0x10B8)) != 0 &&
                *M2C_FIELD(owner, s32 **, 0x10B8) == 99) {
                object = _Znwj(0x90);
                receiver = object;
                mode = -1;
                goto construct;
            }
        }
    }
}
