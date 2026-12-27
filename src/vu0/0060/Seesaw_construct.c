#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void Octaword_fromText(void *, const void *);
M2C_UNK EntityState_construct_base();
M2C_UNK EntityStateMachine_change();
void EntityStateMachineHandle_construct();
M2C_UNK EntityTransform_construct();
void Timer_set(void *, f32);
extern M2C_UNK Seesaw_vtable;
extern M2C_UNK Seesaw_State_out_vtable;
extern M2C_UNK BufferedPosture_vtable;
extern M2C_UNK Posture_vtable;
extern M2C_UNK D_0071B168;
extern M2C_UNK D_0071B640;

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant register for both vector fields. */
register v4sf zero asm("vf0");
void Seesaw_construct(M2C_UNK **arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s0 = arg0;
    Octaword_fromText(sp, &D_0071B640);
    EntityState_construct_base(var_s0, sp);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Seesaw_vtable;
    Timer_set((u8 *)var_s0 + 0x80, 0.0f);
    M2C_FIELD(var_s0, M2C_UNK **, 0x90) = &Posture_vtable;
    EntityTransform_construct((u8 *)var_s0 + 0xA0);
    M2C_FIELD(var_s0, M2C_UNK **, 0x90) = &BufferedPosture_vtable;
    EntityTransform_construct((u8 *)var_s0 + 0x110);
    Timer_set((u8 *)var_s0 + 0x184, 0.0f);
    temp_v0 = _Znwj(4);
    var_s1 = temp_v0;
    EntityStateMachineHandle_construct(temp_v0, var_s0);
    M2C_FIELD(var_s0, M2C_UNK ***, 0x180) = var_s1;
    var_s1 = _Znwj(0x40);
    Octaword_fromText(sp, &D_0071B168);
    EntityState_construct_base(var_s1, sp);
    *var_s1 = &Seesaw_State_out_vtable;
    EntityStateMachine_change(M2C_FIELD(var_s0, M2C_UNK ***, 0x180), var_s1);
    M2C_FIELD(var_s0, v4sf *, 0x60) = M2C_FIELD(var_s0, v4sf *, 0x70) = zero;
    Timer_set((sp + 0x20), 100.0f);
    M2C_FIELD(var_s0, s32 *, 0x190) = 0;
    M2C_FIELD(var_s0, f32 *, 0x18C) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x188) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x184) = M2C_FIELD(sp, f32 *, 0x20);
}
