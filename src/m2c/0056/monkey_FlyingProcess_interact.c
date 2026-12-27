#include "common.h"
#include "m2c_macros.h"

/* Passes the interact phase of a frame on to what the flying monkey is just doing. */
void monkey_FlyingProcess_interact(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
