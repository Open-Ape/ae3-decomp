#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

typedef struct VtObj { void (**vt)(struct VtObj *, s32, s32); } VtObj;

/* Runs the installed continuation, if any, with the action and its owner when the animation finishes. */
void PowerLoaderAnimEnd_onComplete(void *arg0, s32 arg1) {
    VtObj *o = M2C_FIELD(arg0, VtObj **, 8);
    if (o != NULL) {
        (*o->vt)(o, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
