#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 row[4]; } Matrix;

Matrix func_00105710(void *, const char *);

/* The matrix of the node with this name. */
Matrix func_0010F56C(void *arg0, const char *name) {
    return func_00105710(M2C_FIELD(arg0, void **, 0x1C), name);
}
