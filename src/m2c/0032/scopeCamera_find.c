#include "common.h"
#include "m2c_macros.h"

void *cameras_find(M2C_UNK *);
s32 (***playerCamera_findInterface())(M2C_UNK);
extern M2C_UNK D_00697010;

/* Gives the camera of the scope view, or 0 while there is none; many places compare it with the current camera. */
void *scopeCamera_find(void) {
    return cameras_find(&D_00697010);
}
