#include "common.h"
#include "m2c_macros.h"
#include "game/objects/State_majin_jar.h"
void EntityStateMachine_update();
s32 EntityStateMachine_getStateName();

/* Notes the name of the inner state of the jar in the object and updates that state. */
void State_majin_jar_onUpdate(State_majin_jar *self) {
    u8 sp[0x20];
    void *temp_s1;

    temp_s1 = *(void * *)((u8 *)&self->unknown_10 + 4);
    EntityStateMachine_getStateName(sp, (s32)self->member);
    M2C_FIELD(temp_s1, s128 *, 0x890) = (*(s128 *)(sp + 0));
    M2C_FIELD(temp_s1, s128 *, 0x8A0) = (*(s128 *)(sp + 16));
    EntityStateMachine_update((s32)self->member);
}
