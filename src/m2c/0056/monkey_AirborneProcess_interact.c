#include "common.h"
#include "m2c_macros.h"

/* Passes the interact phase of a frame on to the hanging action of the monkey in the air. */
void monkey_AirborneProcess_interact(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
