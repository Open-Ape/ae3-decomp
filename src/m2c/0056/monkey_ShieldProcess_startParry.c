#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* The player strikes while the monkey holds up its shield: leaves it to the process above whether the monkey parries. */
s32 monkey_ShieldProcess_startParry(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}
