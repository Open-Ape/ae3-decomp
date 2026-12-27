#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSPlayStatus_storeTimeAndClears(s8 *);
extern s8 D_00693A28;

/* Called by the save menu to put time and finished games into the values that are saved. */
void mgsPlayStatus_storeTimeAndClearsCurrent(void) {
    MGSPlayStatus_storeTimeAndClears(&D_00693A28);
}
