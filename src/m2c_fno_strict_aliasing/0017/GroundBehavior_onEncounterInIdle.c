#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

typedef struct { s128 lo, hi; } Name;
extern Name D_006CE7A0;
extern const char *D_006A663C;
s32 strncmp(const char *, const char *, u32);
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 zak_gnd_Machine_dispatch(void *, s32);

/* Stops the walk of an enemy that does not stand still anyway and requests the stop event, but ignores the target
 * while the group spawn waits in ambush. */
/* matching device: -fno-strict-aliasing preserves the order of the name copy and data loads. */
s32 GroundBehavior_onEncounterInIdle(GroundBehavior *self, void *arg)
{
    Name key;
    s32 same;
    void **object = (void **)self->link4BC_kind;
    s32 (*call)(void **) = M2C_FIELD(*object, s32 (**)(void **), 8);

    /* matching device: reload the receiver after the virtual slot lookup. */
    __asm__ volatile("" ::: "memory");
    if (call((void **)self->link4BC_kind) == 1) {
        u8 *data = M2C_FIELD(self->actor, u8 **, 16);
        same = 0;
        key = D_006CE7A0;
        if (sameName(M2C_FIELD(data, s128 *, 32), key.lo))
            same = sameName(M2C_FIELD(data, s128 *, 48), key.hi) != 0;
        if ((u8)same)
            return 0;
    }
    if (strncmp(M2C_FIELD(self->actor, char **, 16) + 256, D_006A663C, 3)) {
        self->blend = 0;
        enemy_ActionMachine_dispatch(&self->link4D4, 1);
    }
    zak_gnd_Machine_dispatch(arg, 18);
    return 0;
}
