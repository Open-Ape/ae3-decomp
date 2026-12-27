#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

void monkeyBody_resetMentality(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0xD0);
}
