/* matching device: -Os -G0 -fno-sched-spec keeps the mode load after the null test. */
#include "common.h"
#include "game/entity/MGSBossProcEntity.h"

/* Inferred from the two quadwords passed by address and the mode check at +0xB0. */
struct Name { u128 a, b; };

extern "C" void Matrix_construct(void *);

struct Matrix_0054558C {
    u128 m[4];
    /* matching device: construct the matrix in the outgoing stack slot. */
    Matrix_0054558C() { Matrix_construct(this); }
};

struct Target_0054558C {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 Test(u128, Matrix_0054558C *);
};

extern "C" u128 D_006F9B70;
extern "C" Target_0054558C *entities_find(const Name *);
extern "C" void Entity_kill(void *);

/* Looks for the boss of the fight and tells whether it still exists; without a boss the object removes itself. */
extern "C" s32 MGSBossProcEntity_findBoss(MGSBossProcEntity *self)
{
    *(Target_0054558C **)&self->target = entities_find((Name *)&self->targetName);
    /* matching device: prepare a0 for cleanup on the null edge and after the virtual call. */
    register MGSBossProcEntity *cleanup asm("a0") = self;
    if ((Target_0054558C *)self->target != 0) {
        if (*(s32 *)&self->bossKind != 2) {
            return 1;
        }
        Matrix_0054558C m;
        if ((u8)((Target_0054558C *)self->target)->Test(D_006F9B70, &m)) {
            /* matching device: keep the virtual success return separate from the mode test. */
            __asm__ volatile("" ::: "memory");
            goto ok;
        }
        cleanup = self;
    }
    Entity_kill(cleanup);
    return 0;
ok:
    return 1;
}
