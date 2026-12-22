#include "common.h"

typedef struct VT { u8 pad[0xC]; void (*f)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;

void func_00505C10(Obj *arg0) {
    arg0->vt->f(arg0);
}
