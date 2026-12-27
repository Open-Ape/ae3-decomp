#include "common.h"
#include "m2c_macros.h"

/* Called once per frame before the update; passes the call on to the process that the route action !wait_trigger has
 * started. */
void monkey_RouteWaitTriggerProcess_interact(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
}
