#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* The player strikes with a gadget during the route action !spin: leaves it to the process above whether the monkey
 * dodges. */
s32 monkey_RouteSpinProcess_startParry(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}
