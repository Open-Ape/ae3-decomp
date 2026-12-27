#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK EntityState_changeTo();
void Timer_set(void *, f32);
s32 EntityModel_isMotionFinished();
void **operator_new(s32);
extern M2C_UNK HugeSpecter_IdleState_vtable;
extern s128 D_00718B28;

void HandUpState_onUpdate(void *arg0) {
    s128 buf[2];
    void **obj;

    if (EntityModel_isMotionFinished(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x170)) != 0) {
        obj = operator_new(0x50);
        Octaword_fromText(buf, &D_00718B28);
        EntityState_construct_base(obj, buf);
        *obj = &HugeSpecter_IdleState_vtable;
        Timer_set((u8 *)obj + 0x40, 0.0f);
        EntityState_changeTo(arg0, obj);
    }
}
