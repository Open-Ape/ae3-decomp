#include "common.h"
#include "m2c_macros.h"

typedef struct { void (**vt)(void *, s32); } Obj_001085B4;
void *func_00108280();
void func_001085B4(void) {
    Obj_001085B4 *p = func_00108280();
    if (p != NULL) {
        (*p->vt)(p, 1);
    }
}
