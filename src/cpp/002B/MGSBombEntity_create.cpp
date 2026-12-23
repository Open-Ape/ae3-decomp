#include "game/entity/MGSBombEntity.h"

extern "C" void *_Znwj__002BFD48(s32) __asm__("_Znwj");
extern "C" void MGSBombEntity_construct(MGSBombEntity *, const simd::Octaword *, const char *, Entity *, const Matrix *);
extern s32 D_006939D0; /* number of bombs */

/* Not more than 17 bombs at the same time. */
extern "C" MGSBombEntity *MGSBombEntity_create(const simd::Octaword *name, const char *record, Entity *owner, const Matrix *place)
{
    MGSBombEntity *bomb = 0;
    if (D_006939D0 < 17) {
        MGSBombEntity *created = (MGSBombEntity *)_Znwj__002BFD48(sizeof(MGSBombEntity));
        MGSBombEntity_construct(created, name, record, owner, place);
        bomb = created;
    }
    return bomb;
}
