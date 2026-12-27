#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaClock_exit(void *);
M2C_UNK spriteLayers_delete(M2C_UNK);
M2C_UNK Layout_clear(s32);
M2C_UNK operator_delete(s32);

typedef struct {
    u8 pad[0x18];
#ifndef VERSION_SCPS_15096
    f32 time;
#endif
    s32 group;
} Timer;

/* Destructor copy for derived classes: frees the layout of the film clock and its sprite layer. */
void CinemaClock_destruct_base(void *arg0) {
    Timer *timer = arg0;
    s32 temp_s0;

    Layout_clear(timer->group);
    temp_s0 = timer->group;
    if (temp_s0 != 0) {
        Layout_clear(temp_s0);
        operator_delete(temp_s0);
    }
    CinemaClock_exit(arg0);
    spriteLayers_delete(0xE);
}
