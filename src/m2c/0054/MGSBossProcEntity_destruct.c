#include "common.h"
#include "game/entity/MGSBossProcEntity.h"

typedef struct {
    u128 a, b;
} Name;

typedef void (*Handler)(void);

void mgsStage_setMusic(Name *);

extern u8 MGSBossProcEntity_vtable[];
extern u8 Entity_vtable[];
extern Handler MGSBossEndHandlers[];

void MGSBossProcEntity_destruct(MGSBossProcEntity *self)
{
    Name zero;
    zero.a = 0;
    self->vtable = MGSBossProcEntity_vtable;
    zero.b = 0;
    mgsStage_setMusic(&zero);
    MGSBossEndHandlers[self->bossKind]();
    self->vtable = Entity_vtable;
}
