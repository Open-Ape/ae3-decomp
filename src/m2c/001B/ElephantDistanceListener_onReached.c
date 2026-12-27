#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Records which distance thresholds the player has just crossed toward the elephant. */
void ElephantDistanceListener_onReached(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x6D8) = arg2;
}
