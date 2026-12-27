#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

M2C_UNK CinemaClock_init(void *);
M2C_UNK spriteLayers_create(M2C_UNK, M2C_UNK, M2C_UNK);
void Layout_visitPictures(RecordState *);
void Layout_setFile(RecordState *, void *);
M2C_UNK Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
s32 Layout_findPictureOrFirst(RecordState *, M2C_UNK *);
void *LayoutFinder_find(void *, const void *, const void *, const void *);
extern void *boss_cutinLoader;
extern M2C_UNK D_006C8860;
extern M2C_UNK D_006C8870;
extern M2C_UNK D_006C8878;
extern M2C_UNK D_006C8880;
extern M2C_UNK D_006C8890;
extern M2C_UNK D_006C88A0;
extern M2C_UNK D_006C88A8;
extern M2C_UNK D_006C88B0;

typedef struct {
    u8 pad[0x14];
    s32 unk14;
#ifndef VERSION_SCPS_15096
    f32 time;
#endif
    RecordState *group;
    f32 anim_length;
    s32 start_mark;
    s32 end_mark;
    f32 anim_frame;
    s32 tenths;
    s32 seconds;
    s32 tens;
} Timer;

/* Constructor copy for derived classes: loads the layout "time" and finds its digits and arrows. */
void CinemaClock_construct_base(void *arg0) {
    Timer *timer = arg0;
    RecordState *current;
    RecordState *state;

    spriteLayers_create(0xE, 0x40, 0);
    state = allocate_record_state();
    timer->group = state;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = _Znwj(1);
    }
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, &D_006C8878, &D_006C8860, &D_006C8870));
    Layout_createSprites(state, 0xE);
    Layout_visitPictures(timer->group);
    Layout_clearFlags(timer->group, 4);
    current = timer->group;
    timer->anim_length = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    timer->start_mark = Layout_findPictureOrFirst(current, &D_006C8880);
    timer->end_mark = Layout_findPictureOrFirst(timer->group, &D_006C8890);
    timer->tenths = Layout_findPictureOrFirst(timer->group, &D_006C88A0);
    timer->seconds = Layout_findPictureOrFirst(timer->group, &D_006C88A8);
    timer->tens = Layout_findPictureOrFirst(timer->group, &D_006C88B0);
    timer->anim_frame = 0.0f;
    timer->unk14 = 0;
    CinemaClock_init(arg0);
}

/* Creates the film clock when the film mode starts: loads its layout, finds digits and arrows and sets the time to zero. */
void CinemaClock_construct(void *arg0) {
    Timer *timer = arg0;
    RecordState *current;
    RecordState *state;

    spriteLayers_create(0xE, 0x40, 0);
    state = allocate_record_state();
    timer->group = state;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = _Znwj(1);
    }
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, &D_006C8878, &D_006C8860, &D_006C8870));
    Layout_createSprites(state, 0xE);
    Layout_visitPictures(timer->group);
    Layout_clearFlags(timer->group, 4);
    current = timer->group;
    timer->anim_length = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    timer->start_mark = Layout_findPictureOrFirst(current, &D_006C8880);
    timer->end_mark = Layout_findPictureOrFirst(timer->group, &D_006C8890);
    timer->tenths = Layout_findPictureOrFirst(timer->group, &D_006C88A0);
    timer->seconds = Layout_findPictureOrFirst(timer->group, &D_006C88A8);
    timer->tens = Layout_findPictureOrFirst(timer->group, &D_006C88B0);
    timer->anim_frame = 0.0f;
    timer->unk14 = 0;
    CinemaClock_init(arg0);
}
