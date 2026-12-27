#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

M2C_UNK spriteLayers_create(M2C_UNK, M2C_UNK, M2C_UNK);
void Layout_visitPictures(RecordState *);
void Layout_setFile(RecordState *, void *);
M2C_UNK Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
void *LayoutFinder_find(void *, const void *, const void *, const void *);
M2C_UNK ButtonHelp_resetText(void *);
extern void *boss_cutinLoader;
extern M2C_UNK D_006C60B0;
extern M2C_UNK D_006C60C0;
extern M2C_UNK D_006C60C8;

/* Constructor for derived classes of the button help: loads its pictures on sprite layer 3 and clears the text line. */
void ButtonHelp_construct_base(void *arg0) {
    RecordState *current;
    RecordState *state;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    spriteLayers_create(3, 0x40, 0x10);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 8) = state;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = _Znwj(1);
    }
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, &D_006C60C8, &D_006C60B0, &D_006C60C0));
    Layout_createSprites(state, 3);
    Layout_clearFlags(M2C_FIELD(arg0, RecordState **, 8), 0xC);
    current = M2C_FIELD(arg0, RecordState **, 8);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    Layout_visitPictures(current);
    ButtonHelp_resetText(arg0);
}

/* Sets up the help for the buttons of the film mode: loads its pictures on sprite layer 3 and clears the text line. */
void ButtonHelp_construct(void *arg0) {
    RecordState *current;
    RecordState *state;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    spriteLayers_create(3, 0x40, 0x10);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 8) = state;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = _Znwj(1);
    }
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, &D_006C60C8, &D_006C60B0, &D_006C60C0));
    Layout_createSprites(state, 3);
    Layout_clearFlags(M2C_FIELD(arg0, RecordState **, 8), 0xC);
    current = M2C_FIELD(arg0, RecordState **, 8);
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(current->resource, f32 *, 8) - 1.0f);
    Layout_visitPictures(current);
    ButtonHelp_resetText(arg0);
}
