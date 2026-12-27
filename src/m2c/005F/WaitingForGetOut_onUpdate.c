#include "common.h"
#include "m2c_macros.h"
#include "game/objects/WaitingForGetOut.h"

void *_Znwj(M2C_UNK);
void *cameras_change(void *, s32, f32);
void **playerCamera_findInterface();
int playerCamera_find();
void Octaword_fromText();
void EntityState_construct_base();
void EntityState_changeTo();
f32 rangeCamera_getBlendTime(f32);
extern M2C_UNK WaitingForComeInState_vtable;
extern M2C_UNK D_0071AE90;

void WaitingForGetOut_onUpdate(WaitingForGetOut *self) {
    /* matching device: align the local Name buffer. */
    u8 sp[0x20] __attribute__((aligned(16)));
    f32 temp_f20;
    s32 *temp_t5;
    s32 var_t4;
    void **temp_v0;
    void *temp_s0;
    void *temp_t6;

    if (self->count >= 0xA) {
        temp_t6 = self->owner;
        var_t4 = 0;
        if (M2C_FIELD(temp_t6, u8 *, 0xF70) != 0) {
            temp_t5 = M2C_FIELD(temp_t6, s32 **, 0x10B8);
            /* matching device: retain the start pointer before loading the end. */
            while (0) {}
            if (((s32) ((s32)M2C_FIELD(temp_t6, s32 *, 0x10BC) - (s32)temp_t5) >> 2) != 0) {
                var_t4 = *temp_t5 == 0x63;
            }
        }
        if (var_t4 == 0) {
            temp_v0 = playerCamera_findInterface();
            M2C_FIELD(*temp_v0, void (**)(void **), 0x18)(temp_v0);
            temp_f20 = rangeCamera_getBlendTime(M2C_FIELD(self->owner, f32 *, 0xF38));
            cameras_change((void *)playerCamera_find(), 0, temp_f20);
            temp_s0 = _Znwj(0x50);
            Octaword_fromText(sp, &D_0071AE90);
            EntityState_construct_base(temp_s0, sp);
            M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
            M2C_FIELD(temp_s0, M2C_UNK **, 0) = &WaitingForComeInState_vtable;
            EntityState_changeTo(self, temp_s0);
        }
    }
}
