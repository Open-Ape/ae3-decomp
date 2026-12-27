#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

s32 GroundBehavior_startStationaryIdle();
s32 GroundBehavior_startWander();
s32 GroundBehavior_startPatrol();
s32 GroundBehavior_startAmbush();
f32 Random_float(M2C_UNK *, f32, f32);
extern M2C_UNK gameRandom;

/* Resets the idle flags and sight timers, then starts the selected stationary, patrol, ambush or wandering behavior if
 * supported. */
s32 GroundBehavior_enterIdle(GroundBehavior *self, s32 arg1) {
    f32 temp_f0;
    f32 upper;
    u32 temp_t6;
    void *temp_t7;

    upper = 1.0f;
    temp_t7 = self->actor;
    M2C_FIELD(temp_t7, s8 *, 0x60) = 0;
    M2C_FIELD(temp_t7, s8 *, 0xB4) = 0;
    temp_f0 = Random_float(&gameRandom, 0.0f, upper);
    temp_t6 = (u32)self->state_value;
    self->z594 = temp_f0;
    self->z598 = temp_f0;
    switch (temp_t6) {
    case 1:
        return GroundBehavior_startStationaryIdle(self, arg1);
    case 2:
        return GroundBehavior_startPatrol(self, arg1);
    case 3:
        return GroundBehavior_startAmbush(self, arg1);
    case 0:
    case 4:
        return GroundBehavior_startWander(self, arg1);
    case 5:
    case 6:
    default:
        return 0;
    }
}
