#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Passes a hit during the route action !ambush on to the process that it has started; without one the process above
 * decides. */
s32 monkey_RouteAmbushProcess_onHit(void *arg0) {
    s32 var_v0;
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        var_v0 = M2C_FIELD(*temp_t7, s32 (**)(void **), 8)(temp_t7);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
