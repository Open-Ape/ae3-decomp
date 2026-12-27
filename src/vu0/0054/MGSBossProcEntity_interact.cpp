/* Moves the player to the point that the current handler computes from their position. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "game/entity/MGSBossProcEntity.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void Matrix_construct(Matrix *);

struct Matrix {
    u128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};

extern "C" {
extern const u128 D_006F9B50, D_006F9B60;
typedef s32 (*Handler)(u128 *, Entity *, u128);
extern Handler MGSBossPushHandlers[];
Entity *getPlayer();
s32 MGSBossProcEntity_findBoss(MGSBossProcEntity *);
}

static inline Matrix Translate(Vec t)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    /* matching device: the rows are held as quadwords, which orders the row stores as in the game. */
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = (u128)__builtin_mips5900_prot3w((Words)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((Words)r0);
    m.w = (u128)w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

extern "C" void MGSBossProcEntity_interact(MGSBossProcEntity *self)
{
    if (MGSBossProcEntity_findBoss(self)) {
        Matrix place;
        Entity *player = getPlayer();
        player->getMatrix(D_006F9B50, &place);
        u128 point;
        Handler handler = MGSBossPushHandlers[self->bossKind];
        if (handler(&point, self->target, place.w)) {
            ((ForcePart *)player->query(D_006F9B60))->push(Translate((Vec)point), 3);
        }
    }
}
