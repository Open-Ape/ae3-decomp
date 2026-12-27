#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(void *, f32);

/* Counts the frames and the time since this test state began; nothing else happens. */
void State_debug_onUpdate(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) + 1);
    Timer_advance(arg0 + 0x44, 1.0f);
}
