#include "common.h"
#include "m2c_macros.h"
#include "record_state.h"

M2C_UNK spriteLayers_create(M2C_UNK, M2C_UNK, M2C_UNK);
void Layout_visitPictures(RecordState *);
void Layout_setFile(RecordState *, void *);
M2C_UNK Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
void *LayoutFinder_find(void *, const void *, const void *, const void *);

extern void *boss_cutinLoader;
extern M2C_UNK D_006CB9C0;
extern M2C_UNK D_006CB9D8;
extern M2C_UNK D_006CB9E0;

/* Sets up the list of sound effects: loads its pictures and starts on the first of three pages. */
void SoundMenu_construct(void *arg0) {
    s32 *var_t6;
    s32 var_t5;
    RecordState *state;

    var_t5 = 7;
    var_t6 = arg0 + 0x18;
    do {
        *var_t6 = 0;
        var_t5 -= 1;
        var_t6 += 1;
    } while (var_t5 != -1);
    spriteLayers_create(0x11, 0x10, 0);
    state = allocate_record_state();
    M2C_FIELD(arg0, RecordState **, 0) = state;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = _Znwj(1);
    }
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, &D_006CB9E0, &D_006CB9C0, &D_006CB9D8));
    Layout_createSprites(state, 0x11);
    Layout_clearFlags(M2C_FIELD(arg0, RecordState **, 0), 0xC);
    Layout_visitPictures(M2C_FIELD(arg0, RecordState **, 0));
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 1;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(M2C_FIELD(arg0, RecordState **, 0)->resource, f32 *, 8) - 1.0f);
}
