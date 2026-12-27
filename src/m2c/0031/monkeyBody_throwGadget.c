#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK monkeyBody_throwGadgetTo();

void monkeyBody_throwGadget(void *arg0) {
    monkeyBody_throwGadgetTo(arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s128 *, 0x50));
}
