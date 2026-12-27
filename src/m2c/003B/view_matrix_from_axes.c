#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

void I3dMatrix_setIdentity(Matrix out);
void I3dVector_crossProduct(Vector out, const Vector a, const Vector b);
void I3dVector_normalize(Vector out, const Vector in);
/* matching device: the definitions of the next two read const matrices; only the C type differs. */
void I3dMatrix_translate(Matrix out, Matrix in, const Vector offset);
void I3dMatrix_invertAffine(Matrix out, Matrix in);

/* Builds a view matrix from a position, a forward direction and an up direction. */
void I3dMatrix_makeView(Matrix view, const Vector position, const Vector forward, const Vector up)
{
    Matrix world;
    Vector side;

    I3dMatrix_setIdentity(world);
    I3dVector_crossProduct(side, up, forward);
    I3dVector_normalize(world[0], side);
    I3dVector_normalize(world[2], forward);
    I3dVector_crossProduct(world[1], world[2], world[0]);
    I3dMatrix_translate(world, world, position);
    I3dMatrix_invertAffine(view, world);
}
