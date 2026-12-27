#include "common.h"
#include "m2c_macros.h"

M2C_UNK SnapWatch_update(s32);

/* Called once per frame before the update; notes where the mark of the object is now, to which the monkey is fixed. */
void monkey_RouteSnapStayProcess_interact(void *arg0) {
    void **temp_t7;

    SnapWatch_update(arg0 + 0x20);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
