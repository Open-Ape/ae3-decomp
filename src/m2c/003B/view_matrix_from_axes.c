#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

void func_003BDCA0(Matrix out);
void func_003BDE90(Vector out, const Vector a, const Vector b);
void func_003BDF08(Vector out, const Vector in);
/* matching device: the definitions of the next two read const matrices; only the C type differs. */
void func_003BDF70(Matrix out, Matrix in, const Vector offset);
void func_003BDFA8(Matrix out, Matrix in);

/* Builds a view matrix from a position, a forward direction and an up direction. */
void func_003BE4D0(Matrix view, const Vector position, const Vector forward, const Vector up)
{
    Matrix world;
    Vector side;

    func_003BDCA0(world);
    func_003BDE90(side, up, forward);
    func_003BDF08(world[0], side);
    func_003BDF08(world[2], forward);
    func_003BDE90(world[1], world[2], world[0]);
    func_003BDF70(world, world, position);
    func_003BDFA8(view, world);
}
