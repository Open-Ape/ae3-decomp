#include "common.h"
#include "m2c_macros.h"

/* Forgets an earlier entry and an earlier hit, so that the order can wait anew. */
void OrderOnDamage_start(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x91) = 0;
    M2C_FIELD(arg0, s8 *, 0x90) = 0;
}
