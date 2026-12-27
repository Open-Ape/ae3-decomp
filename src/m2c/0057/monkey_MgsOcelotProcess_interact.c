#include "common.h"
#include "m2c_macros.h"

/* Passes the interaction step of a frame on to the inner process of the Ocelot monkey, if there is one. */
void monkey_MgsOcelotProcess_interact(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
