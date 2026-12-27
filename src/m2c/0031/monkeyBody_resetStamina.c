#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Gives a monkey its full stamina again; nobody calls it. */
void monkeyBody_resetStamina(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 8), f32 *, 0x36C);
}
