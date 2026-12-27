#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSPlayStatus_store(s8 *);
extern s8 D_00693A28;

/* Called when the player object goes away, so that ammunition and health survive the change of the area. */
void mgsPlayStatus_storeCurrent(void) {
    MGSPlayStatus_store(&D_00693A28);
}
