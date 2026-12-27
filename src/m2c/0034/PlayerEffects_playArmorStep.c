#include "common.h"
#include "m2c_macros.h"

void *(***operator_new(M2C_UNK))(M2C_UNK);
void PlayerEffects_playSoundAtBody(void *, void *);
extern void *(**gameRandom)(M2C_UNK *);
extern void *(*PlayerState_vtable)(M2C_UNK **);
extern void *(*PlayerDebugCylinder_vtable)(M2C_UNK **);
extern void *(*PlayerDebugSphere_vtable)(M2C_UNK **);
extern void *(*PlayerDebugCapsule_vtable)(M2C_UNK **);
extern void *(*PlayerCaught_vtable)(M2C_UNK **);
extern void *(*SimpleCatch_vtable)(M2C_UNK **);
extern void *(*CatchAction_vtable)(M2C_UNK **);
extern void *(*CatchTarget_Player_vtable)(M2C_UNK **);
extern void *(*CatchTarget_Monkey_vtable)(M2C_UNK **);
extern void *D_00711FA8;

/* Plays the step of heavy armor in place of the normal sound of the ground. */
void PlayerEffects_playArmorStep(void *arg0) {
    PlayerEffects_playSoundAtBody(arg0, &D_00711FA8);
    return;
}
