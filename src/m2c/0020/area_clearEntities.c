#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameras_deleteAll();
M2C_UNK soundFilter_setAllMuted(M2C_UNK);
M2C_UNK luaParams_clear();
void entities_clear();

/* Deletes all entities of the area, with new sounds blocked meanwhile, then all cameras and the values that the
 * scripts have set; called when the scene ends or restarts. */
void area_clearEntities(void) {
    soundFilter_setAllMuted(1);
    entities_clear();
    soundFilter_setAllMuted(0);
    cameras_deleteAll();
    luaParams_clear();
}
