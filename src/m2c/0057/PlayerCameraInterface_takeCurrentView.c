#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void FollowCamera_takeCurrentView(void *, s128, s32);

/* Matches the displayed view while preserving pitch before switching back from a limit or range camera. */
void PlayerCameraInterface_takeCurrentView(void *arg0) {
    void **temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 8);
    temp_a0 = M2C_FIELD(temp_s0, void ***, 0x8C);
    FollowCamera_takeCurrentView((u8 *)temp_s0 + 0xA0, M2C_FIELD(*temp_a0, s128 (**)(void **), 8)(temp_a0), 0);
    M2C_FIELD(temp_s0, s8 *, 0x4EC) = 1;
}
