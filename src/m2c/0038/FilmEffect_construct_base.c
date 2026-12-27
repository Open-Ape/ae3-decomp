#include "common.h"
#include "record_state.h"

typedef struct {
    _Bool ready;
    s32 f04;
    s32 f08;
    RecordState *state;
} Obj0038CD90;

s32 spriteLayers_create(s32, s32, s32);
void Layout_setFile(RecordState *, void *);
void Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
void *LayoutFinder_find(void *, const void *, const void *, const void *);
extern void *boss_cutinLoader;
extern void *filmEffect_layoutName;
extern char D_0071E110[];
extern char D_0071E118[];
extern s32 filmEffect_frame;

/* The constructor is kept twice in retail (base-object and complete-object copies). */
static inline void construct(Obj0038CD90 *self) {
    RecordState *state;

    spriteLayers_create(0x20, 0x10, 0x10);
    state = allocate_record_state();
    self->state = state;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = _Znwj(1);
    }
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, filmEffect_layoutName, D_0071E110, D_0071E118));
    Layout_createSprites(state, 0x20);
    Layout_clearFlags(self->state, 4);
    self->f04 = 0;
    self->ready = 0;
    filmEffect_frame = 0;
}

void FilmEffect_construct_base(Obj0038CD90 *self) {
    construct(self);
}

void FilmEffect_construct(Obj0038CD90 *self) {
    construct(self);
}
