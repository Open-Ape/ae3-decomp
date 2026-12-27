#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Passes the action machine and the ground generator's state machine to the optional continuation when the animation
 * action completes. */
void GroundGeneratorAnimEnd_onComplete(void *arg0, s32 arg1) {
    void (***temp_t7)(void *, s32, s32);

    temp_t7 = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (temp_t7 != NULL) {
        (**temp_t7)(temp_t7, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
