#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
struct Matrix { u128 row[4]; };
struct Joint { u8 pad[0x20]; s32 parent; u8 pad24[12]; };
struct Skeleton { s32 pad, count, pad8[2]; Joint *joints; };

extern "C" {
void func_00441F40(void *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);

static inline Matrix product(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F40(&m);
    func_00441F70(&m, &a, &b);
    return m;
}

void func_0023D694(Skeleton *s, Matrix *world, const Matrix *local)
{
    for (s32 i = 0; i < s->count; i++) {
        s32 parent = s->joints[i].parent;
        if (parent >= 0) {
            world[i] = product(world[parent], local[i]);
        } else {
            world[i] = local[i];
        }
    }
}
}
