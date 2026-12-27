#include "common.h"
#include "m2c_macros.h"

/* Passes the interaction step of a frame on to the rage or the throwing of snow, whichever the mad monkey is busy with. */
void monkey_MadShovelProcess_interact(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
