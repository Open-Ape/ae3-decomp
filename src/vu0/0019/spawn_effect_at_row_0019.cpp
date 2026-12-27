#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* The VU0 constant register (0, 0, 0, 1). */
register Vec vf0 asm("vf0");

struct Name {
    u128 lo, hi;
};

struct Matrix {
    u128 row[4];
};

extern "C" {
extern const Name D_006D2520, D_006D2550;
extern const char D_006D2540[];
/* matching device: typed arguments and an ignored result; the definition returns a pointer and takes the name and
   text as s32 and both vectors as s128. */
void Exploade_create(const Name &, const char *, u128, Vec, s32);
}

/* Starts a named effect from a private copy of its name. */
static inline void startEffect(const Name &name, const char *clip, u128 position, Vec direction, s32 owner)
{
    Name copy = name;
    Exploade_create(copy, clip, position, direction, owner);
}

extern "C" {
/* Table callbacks. Each one starts its own effect at the second row of the given matrix. */
void enemy_ExplodingStoneListener_onHitWall(void *self, Matrix matrix)
{
    startEffect(D_006D2520, D_006D2540, matrix.row[1], vf0, 0);
}

/* Is called when the thrown exploding stone strikes an object and creates a gnd_sht2 explosion at the reported position. */
void enemy_ExplodingStoneListener_onHitObject(void *self, Matrix matrix)
{
    startEffect(D_006D2550, D_006D2540, matrix.row[1], vf0, 0);
}
}
