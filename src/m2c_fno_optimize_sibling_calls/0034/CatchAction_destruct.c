#include "common.h"
#include "m2c_macros.h"
void CameraRequest_destruct_base(void **arg0);
void Costume_showWeapon(void *, u8);
void ModelNode_setMaterial(void *arg0, s32 arg1);
void CatchList_endAll(void *arg0);
void CatchAction_endGetyou(void *, u8);
void PlayerState_deleteInner(void *arg0);
void AimList_clear(void *);
extern M2C_UNK PlayerState_vtable;
extern M2C_UNK CatchAction_vtable;
extern M2C_UNK CatchCamera_vtable;
typedef f32 (*Callback)(f32);
f32 easeInOut(f32);

/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* Ends the catching action: forgets all targets, shows the weapon again, lets three blends run out and lets the stage
 * go on if it was stopped. */
void CatchAction_destruct(void *arg0) {
    f32 temp_f3;
    f32 temp_f6;
    void *temp_s0;
    void *temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &CatchAction_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    CatchList_endAll(M2C_FIELD(temp_s0, void **, 0x40C));
    /* matching device: name the first zero before the two clamped stores. */
    f32 zero = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x144) = zero;
    M2C_FIELD(temp_s0, f32 *, 0x160) = 0.0f;
    temp_f6 = EE_fminn(0.0f, 0.5f);
    temp_f3 = EE_fminn(0.0f, 0.3f);
    M2C_FIELD(temp_s0, Callback *, 0x14C) = easeInOut;
    M2C_FIELD(temp_s0, Callback *, 0x168) = easeInOut;
    M2C_FIELD(temp_s0, f32 *, 0x158) = M2C_FIELD(temp_s0, f32 *, 0x154);
    M2C_FIELD(temp_s0, f32 *, 0x144) = temp_f3;
    M2C_FIELD(temp_s0, Callback *, 0x184) = easeInOut;
    M2C_FIELD(temp_s0, f32 *, 0x174) = M2C_FIELD(temp_s0, f32 *, 0x170);
    M2C_FIELD(temp_s0, f32 *, 0x190) = M2C_FIELD(temp_s0, f32 *, 0x18C);
    M2C_FIELD(temp_s0, f32 *, 0x164) = 0.5f;
    M2C_FIELD(temp_s0, f32 *, 0x180) = 0.5f;
    M2C_FIELD(temp_s0, f32 *, 0x160) = temp_f6;
    M2C_FIELD(temp_s0, f32 *, 0x17C) = temp_f6;
    void *group = M2C_FIELD(temp_s0, void **, 4);
    M2C_FIELD(temp_s0, f32 *, 0x148) = 0.3f;
    M2C_FIELD(temp_s0, f32 *, 0x15C) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x178) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x194) = 0.0f;
    Costume_showWeapon(group, 1);
    void *parent = M2C_FIELD(temp_s0, void **, 0x2E4);
    void *receiver = M2C_FIELD(parent, void **, 4);
    M2C_FIELD(temp_s0, f32 *, 0x918) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x83C) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x8C0) = 1.0f;
    ModelNode_setMaterial(receiver, -1);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x40C);
    AimList_clear(temp_s1);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x47C) = 0;
    if (M2C_FIELD(arg0, u8 *, 0x150) != 0) {
        CatchAction_endGetyou(arg0, 1);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x184) = &CatchCamera_vtable;
    CameraRequest_destruct_base(arg0 + 0x184);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
}
