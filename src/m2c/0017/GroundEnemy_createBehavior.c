#include "common.h"
#include "m2c_macros.h"

void GroundBehavior_construct(void *, void *);
void **operator_new();

/* Creates and attaches the behavior object during enemy startup and returns the result of starting it with the ground
 * state machine. */
s32 GroundEnemy_createBehavior(void *arg0) {
    void **temp_v0;

    temp_v0 = operator_new(0x6F0);
    GroundBehavior_construct(temp_v0, arg0);
    M2C_FIELD(arg0, void ***, 0x74) = temp_v0;
    M2C_FIELD(arg0, void ***, 0x70) = temp_v0;
    return M2C_FIELD(*temp_v0, s32 (**)(void **, void *), 0x104)(temp_v0, (u8 *)arg0 + 0x74);
}
