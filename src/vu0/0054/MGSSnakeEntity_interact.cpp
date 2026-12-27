/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "game/entity/MGSSnakeEntity.h"
#include "game/entity/parts.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() throw();
};

extern "C" {
extern const u128 D_006FCFA0; /* "force" */
Entity *getPlayer() throw();
s32 mgsSnake_findPlayerPush(u128 *, u128) throw();
}

/* An identity rotation and a position. */
static inline Matrix Translate(u128 t)
{
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.w = (u128)w;
    m.x = (u128)r0;
    m.y = (u128)r1;
    m.z = (u128)r2;
    return Matrix(m);
}

/* Moves the named part of the player to the point looked up for the actor. */
extern "C" void MGSSnakeEntity_interact(MGSSnakeEntity *self)
{
    u128 point;
    if (mgsSnake_findPlayerPush(&point, self->place)) {
        Entity *target = getPlayer();
        ForcePart *force = (ForcePart *)target->query(D_006FCFA0);
        force->push(Translate(point), 3);
    }
}
