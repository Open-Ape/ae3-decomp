#include "common.h"
#include "m2c_macros.h"

typedef struct VT { void *f0; void *f4; void *f8; void (*fC)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;
/* Called once per frame before the update; passes the call on to the process that the behaviour of a monkey that jumps
 * out first has started. */
void monkey_BailoutProcess_interact(void *arg0) {
    Obj *o = M2C_FIELD(arg0, Obj **, 8);
    if (o != NULL) {
        o->vt->fC(o);
    }
}
