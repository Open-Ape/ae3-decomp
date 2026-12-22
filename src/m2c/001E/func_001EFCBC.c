#include "common.h"

typedef struct VT { void *f0; void *f4; void *f8; void (*fC)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;
void func_001EFCBC(Obj *arg0) {
    arg0->vt->fC(arg0);
}
