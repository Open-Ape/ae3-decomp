#include "common.h"
#include "m2c_macros.h"

int zak_gnd_Machine_dispatch(void *, int);
int enemy_ActionMachine_dispatch(void *, int);

typedef s32 (*Query)(void **);

/* When the genie starts dancing, stops the current move and requests the dance if the enemy is on the navigation mesh
 * with its jump and Bearclaw actions idle. */
s32 GroundGenieListener_onDanceStart(void *self)
{
    s32 state;
    void *owner = M2C_FIELD(self, void **, 8);
    void *other;

    /* matching device: reload the receiver separately from its vtable lookup. */
    if (M2C_FIELD(M2C_FIELD(owner, void **, 8), s32 *, 0x48) != 0 &&
        (state = M2C_FIELD(*M2C_FIELD(owner, void ** const volatile *, 0x4E4), Query *, 8)(
            M2C_FIELD(owner, void ***, 0x4E4))) == 2 &&
        (other = M2C_FIELD(self, void **, 8),
         M2C_FIELD(*M2C_FIELD(other, void ** const volatile *, 0x544), Query *, 8)(
            M2C_FIELD(other, void ***, 0x544)) == state)) {
        enemy_ActionMachine_dispatch(M2C_FIELD(self, u8 **, 8) + 0x4D4, 1);
        zak_gnd_Machine_dispatch(M2C_FIELD(self, void **, 4), 5);
        return 1;
    }
    return 0;
}
