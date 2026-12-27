#include "common.h"
#include "m2c_macros.h"

/* Asks for one more exchange of the cache with the sound memory, which brings in the samples for the genie's dance or
 * puts the earlier ones back. */
void SpuCache_requestExchange(void **arg0) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_t6, s32 *, 0x20) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x20) + 1);
}
