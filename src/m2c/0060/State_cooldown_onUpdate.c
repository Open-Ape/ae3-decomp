#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void Octaword_fromText(void *, const void *);
M2C_UNK EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(void *, f32);
void Timer_advance(void *, f32);
extern M2C_UNK State_watching_trigger_vtable;
extern M2C_UNK D_0071B0C8;

void State_cooldown_onUpdate(void *arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK **var_s0;
    void *var_s1;

    var_s1 = arg0;
    Timer_advance(arg0 + 0x40, 1.0f);
    var_s0 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x14), M2C_UNK ***, 0x14);
    Timer_set((sp + 0x20), M2C_FIELD(var_s1, f32 *, 0x40) + 6.0f);
    M2C_FIELD(var_s0, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x20);
    if (M2C_FIELD(var_s1, f32 *, 0x40) >= 5.0f) {
        var_s0 = _Znwj(0x40);
        Octaword_fromText(sp, &D_0071B0C8);
        EntityState_construct_base(var_s0, sp);
        *var_s0 = &State_watching_trigger_vtable;
        EntityState_changeTo(var_s1, var_s0);
    }
}
