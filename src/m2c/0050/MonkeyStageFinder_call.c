#include "common.h"

typedef struct VT { u8 pad[0xC]; void (*f)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;

/* Hands an entry of the map on to the function of the visitor for lists of monkeys. */
void MonkeyStageFinder_call(Obj *arg0) {
    arg0->vt->f(arg0);
}
