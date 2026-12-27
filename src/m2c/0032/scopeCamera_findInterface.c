#include "common.h"
#include "m2c_macros.h"

void **cameras_find();
s32 (***playerCamera_findInterface())(M2C_UNK);
extern M2C_UNK D_00697010;
extern s128 D_007095E0;

/* Gives the part of the scope camera through which the scope view sets eye height and direction; the camera has to
 * exist. */
void **scopeCamera_findInterface(void) {
    void **temp_v0;

    temp_v0 = cameras_find(&D_00697010);
    return M2C_FIELD(*temp_v0, void **(**)(void **, s128), 0x18)(temp_v0, D_007095E0);
}
