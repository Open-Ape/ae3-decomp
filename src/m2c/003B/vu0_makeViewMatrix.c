#include "common.h"
#include "m2c_macros.h"

void vu0_setIdentityMatrix(void *);
void vu0_crossProduct(void *, void *, void *);
void vu0_normalizeVector(void *, void *);
s32 vu0_invertAffineMatrix(void *, void *);
void vu0_translateMatrix(void *, void *, const void *);

/* Builds the view matrix of a camera from its position, forward direction and up direction. No caller in the game. */
void vu0_makeViewMatrix(void *arg0, const void *translation, void *arg2, void *arg3) {
    struct { s128 matrix[4]; s128 cross; } local;

    vu0_setIdentityMatrix(local.matrix);
    vu0_crossProduct(&local.cross, arg3, arg2);
    vu0_normalizeVector(local.matrix, &local.cross);
    vu0_normalizeVector(&local.matrix[2], arg2);
    vu0_crossProduct(&local.matrix[1], &local.matrix[2], local.matrix);
    vu0_translateMatrix(local.matrix, local.matrix, translation);
    vu0_invertAffineMatrix(arg0, local.matrix);
}
