#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Stores the gun position and beam endpoint for the next laser draw pass. */
void enemy_MonkeyUfoLaser_setEndpoints(void *arg0, s128 *arg1, s128 *arg2) {
    M2C_FIELD(arg0, s128 *, 0) = (s128) *arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) *arg2;
}
