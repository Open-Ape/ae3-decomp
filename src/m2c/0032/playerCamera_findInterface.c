#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s32))(M2C_UNK);
void **cameras_find();
s128 *playerCamera_getName();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_007095D0;

/* Gives the part of the player's camera through which actions, bosses and settings steer it. */
void **playerCamera_findInterface(void) {
    void **temp_v0;

    temp_v0 = cameras_find(playerCamera_getName());
    return M2C_FIELD(*temp_v0, void **(**)(void **, s128), 0x18)(temp_v0, D_007095D0);
}
