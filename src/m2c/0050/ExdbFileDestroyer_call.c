#include "common.h"

typedef struct VT { u8 pad[0xC]; void (*f)(void *); } VT;
typedef struct Obj { VT *vt; } Obj;

/* Passes one entry of the list of raw table files on to the function that frees its record. */
void ExdbFileDestroyer_call(Obj *arg0) {
    arg0->vt->f(arg0);
}
