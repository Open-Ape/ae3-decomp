#include "common.h"

typedef struct { s128 row[4]; } Matrix;

s32 func_0010F378(void *, const char *);
Matrix func_0010F6E8(void *, s32);

/* The matrix of the node with this name. */
Matrix func_0010F69C(void *arg0, const char *name) {
    return func_0010F6E8(arg0, func_0010F378(arg0, name));
}
