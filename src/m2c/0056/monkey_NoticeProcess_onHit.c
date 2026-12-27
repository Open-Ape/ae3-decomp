#include "common.h"
#include "m2c_macros.h"

/* On land it leaves the answer to a hit to the process above; in water a hit on the startled monkey has no effect. */
s32 monkey_NoticeProcess_onHit(void *arg0) {
    return (M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x40) == 0) ? 0 : 3;
}
