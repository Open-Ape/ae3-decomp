#include "common.h"
#include "m2c_macros.h"

typedef struct C5E84_s {
    s32 f0;
    s32 f4;
    struct C5E84_s *f8;
    struct C5E84_s *fC;
    s32 f10;
} C5E84_s;

/* Adds a newly allocated task to a task list and sets the functions that run it in every frame and that free it. */
C5E84_s *mgsTasks_add(C5E84_s **arg0, C5E84_s *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg1 != NULL) {
        arg1->f10 = arg2;
        arg1->fC = *arg0;
        arg1->f8 = 0;
        arg1->f0 = arg3;
        arg1->f4 = arg4;
        *arg0 = arg1;
    }
    return arg1;
}
