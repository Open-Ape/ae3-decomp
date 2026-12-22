#include "common.h"
#include "m2c_macros.h"

typedef struct { void (**vt)(void *, s32); } Obj_0010857C;
void *func_00108280();
void func_0010857C(void) {
    Obj_0010857C *p = func_00108280();
    if (p != NULL) {
        (*p->vt)(p, 0);
    }
}
