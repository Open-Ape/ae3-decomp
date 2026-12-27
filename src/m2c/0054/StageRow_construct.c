#include "record_state.h"
#include "m2c_macros.h"

extern void *boss_cutinLoader;
void *LayoutFinder_find(void *, const void *, const void *, const void *);
void Layout_setFile(RecordState *, void *);
s32 Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
void Layout_setTextureMode(RecordState *, s32);
void Layout_visitPictures(RecordState *);
s32 Layout_findPictureOrFirst(RecordState *, const char *);
extern const char D_006F8650[], D_006F8660[], D_006F86E8[];
extern const char D_006F86F8[], D_006F8708[], D_006F8718[], D_006F8728[];
extern const char D_006F8738[], D_006F8748[], D_006F8758[], D_006F8768[];
extern const char D_006F8778[], D_006F8788[], D_006F8798[], D_006F87A8[];
extern const char D_006F87B8[], D_006F87C8[], D_006F87D8[], D_006F87E8[];
extern const char D_006F87F8[], D_006F8808[], D_006F8818[], D_006F8828[];
extern const char D_006F8838[], D_006F8848[], D_006F8858[], D_006F8868[];
extern const char D_006F8878[], D_006F8888[], D_006F8898[], D_006F88B0[];
extern const char D_006F88C0[], D_006F88D0[], D_006F88E0[], D_006F88F0[];
extern const char D_006F8900[], D_006F8910[], D_006F8920[], D_006F8930[];
extern const char D_006F8940[], D_006F8950[], D_006F8960[], D_006F8970[];
extern const char D_006F8980[], D_006F8998[], D_006F89A8[], D_006F89B8[];
extern const char D_006F89C8[], D_006F89D8[], D_006F89E8[], D_006F89F8[];
extern const char D_006F8A08[], D_006F8A18[], D_006F8A28[], D_006F8A38[];
extern const char D_006F8A48[], D_006F8A58[], D_006F8A68[], D_006F8A80[];
extern const char D_006F8A90[], D_006F8AA0[], D_006F8AB0[], D_006F8AC0[];
extern const char D_006F8AD0[], D_006F8AE0[], D_006F8AF0[], D_006F8B00[];
extern const char D_006F8B10[], D_006F8B20[], D_006F8B30[], D_006F8B40[];
extern const char D_006F8B50[], D_006F8B60[], D_006F8B70[], D_006F8B80[];
extern const char D_006F8B90[], D_006F8BA0[], D_006F8BB0[], D_006F8BC0[];
extern const char D_006F8BD0[], D_006F8BE0[], D_006F8BF0[], D_006F8C00[];
extern const char D_006F8C10[], D_006F8C20[], D_006F8C30[], D_006F8C40[];

typedef struct {
    s32 word0, word4;
    s16 ids[84];
    f32 position[28], scale[28];
    s32 word190;
} Entries;

typedef struct {
    RecordState *state;
    f32 duration;
    Entries entries;
} Panel;

/* Loads the row of 28 stage icons, finds base, picture and light of each, and starts their animations 6 frames apart. */
void StageRow_construct(Panel *panel)
{
    s32 i;
    f32 offset = 0.0f;
    RecordState *state = allocate_record_state();
    panel->state = state;
    if (boss_cutinLoader == NULL)
        boss_cutinLoader = _Znwj(1);
    Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, D_006F86E8, D_006F8650, D_006F8660));
    Layout_createSprites(state, 15);
    Layout_clearFlags(panel->state, 12);
    Layout_setTextureMode(panel->state, 5);
    Layout_visitPictures(panel->state);
    panel->duration = M2C_FIELD(panel->state->resource, f32 *, 8) - 1.0f;
    for (i = 0; i < 28; i++) {
        f32 duration = panel->duration;
        Entries *entries = &panel->entries;
        entries->position[i] = offset;
        if (duration <= offset)
            offset -= duration;
        else
            offset += 6.0f;
        entries->scale[i] = 1.0f;
    }
    panel->entries.word190 = 0;
    panel->entries.ids[0] = Layout_findPictureOrFirst(panel->state, D_006F86F8);
    panel->entries.ids[1] = Layout_findPictureOrFirst(panel->state, D_006F8708);
    panel->entries.ids[2] = Layout_findPictureOrFirst(panel->state, D_006F8718);
    panel->entries.ids[3] = Layout_findPictureOrFirst(panel->state, D_006F8728);
    panel->entries.ids[4] = Layout_findPictureOrFirst(panel->state, D_006F8738);
    panel->entries.ids[5] = Layout_findPictureOrFirst(panel->state, D_006F8748);
    panel->entries.ids[6] = Layout_findPictureOrFirst(panel->state, D_006F8758);
    panel->entries.ids[7] = Layout_findPictureOrFirst(panel->state, D_006F8768);
    panel->entries.ids[8] = Layout_findPictureOrFirst(panel->state, D_006F8778);
    panel->entries.ids[9] = Layout_findPictureOrFirst(panel->state, D_006F8788);
    panel->entries.ids[10] = Layout_findPictureOrFirst(panel->state, D_006F8798);
    panel->entries.ids[11] = Layout_findPictureOrFirst(panel->state, D_006F87A8);
    panel->entries.ids[12] = Layout_findPictureOrFirst(panel->state, D_006F87B8);
    panel->entries.ids[13] = Layout_findPictureOrFirst(panel->state, D_006F87C8);
    panel->entries.ids[14] = Layout_findPictureOrFirst(panel->state, D_006F87D8);
    panel->entries.ids[15] = Layout_findPictureOrFirst(panel->state, D_006F87E8);
    panel->entries.ids[16] = Layout_findPictureOrFirst(panel->state, D_006F87F8);
    panel->entries.ids[17] = Layout_findPictureOrFirst(panel->state, D_006F8808);
    panel->entries.ids[18] = Layout_findPictureOrFirst(panel->state, D_006F8818);
    panel->entries.ids[19] = Layout_findPictureOrFirst(panel->state, D_006F8828);
    panel->entries.ids[20] = Layout_findPictureOrFirst(panel->state, D_006F8838);
    panel->entries.ids[21] = Layout_findPictureOrFirst(panel->state, D_006F8848);
    panel->entries.ids[22] = Layout_findPictureOrFirst(panel->state, D_006F8858);
    panel->entries.ids[23] = Layout_findPictureOrFirst(panel->state, D_006F8868);
    panel->entries.ids[24] = Layout_findPictureOrFirst(panel->state, D_006F8878);
    panel->entries.ids[25] = Layout_findPictureOrFirst(panel->state, D_006F8888);
    panel->entries.ids[26] = Layout_findPictureOrFirst(panel->state, D_006F8898);
    panel->entries.ids[27] = Layout_findPictureOrFirst(panel->state, D_006F88B0);
    panel->entries.ids[28] = Layout_findPictureOrFirst(panel->state, D_006F88C0);
    panel->entries.ids[29] = Layout_findPictureOrFirst(panel->state, D_006F88D0);
    panel->entries.ids[30] = Layout_findPictureOrFirst(panel->state, D_006F88E0);
    panel->entries.ids[31] = Layout_findPictureOrFirst(panel->state, D_006F88F0);
    panel->entries.ids[32] = Layout_findPictureOrFirst(panel->state, D_006F8900);
    panel->entries.ids[33] = Layout_findPictureOrFirst(panel->state, D_006F8910);
    panel->entries.ids[34] = Layout_findPictureOrFirst(panel->state, D_006F8920);
    panel->entries.ids[35] = Layout_findPictureOrFirst(panel->state, D_006F8930);
    panel->entries.ids[36] = Layout_findPictureOrFirst(panel->state, D_006F8940);
    panel->entries.ids[37] = Layout_findPictureOrFirst(panel->state, D_006F8950);
    panel->entries.ids[38] = Layout_findPictureOrFirst(panel->state, D_006F8960);
    panel->entries.ids[39] = Layout_findPictureOrFirst(panel->state, D_006F8970);
    panel->entries.ids[40] = Layout_findPictureOrFirst(panel->state, D_006F8980);
    panel->entries.ids[41] = Layout_findPictureOrFirst(panel->state, D_006F8998);
    panel->entries.ids[42] = Layout_findPictureOrFirst(panel->state, D_006F89A8);
    panel->entries.ids[43] = Layout_findPictureOrFirst(panel->state, D_006F89B8);
    panel->entries.ids[44] = Layout_findPictureOrFirst(panel->state, D_006F89C8);
    panel->entries.ids[45] = Layout_findPictureOrFirst(panel->state, D_006F89D8);
    panel->entries.ids[46] = Layout_findPictureOrFirst(panel->state, D_006F89E8);
    panel->entries.ids[47] = Layout_findPictureOrFirst(panel->state, D_006F89F8);
    panel->entries.ids[48] = Layout_findPictureOrFirst(panel->state, D_006F8A08);
    panel->entries.ids[49] = Layout_findPictureOrFirst(panel->state, D_006F8A18);
    panel->entries.ids[50] = Layout_findPictureOrFirst(panel->state, D_006F8A28);
    panel->entries.ids[51] = Layout_findPictureOrFirst(panel->state, D_006F8A38);
    panel->entries.ids[52] = Layout_findPictureOrFirst(panel->state, D_006F8A48);
    panel->entries.ids[53] = Layout_findPictureOrFirst(panel->state, D_006F8A58);
    panel->entries.ids[54] = Layout_findPictureOrFirst(panel->state, D_006F8A68);
    panel->entries.ids[55] = Layout_findPictureOrFirst(panel->state, D_006F8A80);
    panel->entries.ids[56] = Layout_findPictureOrFirst(panel->state, D_006F8A90);
    panel->entries.ids[57] = Layout_findPictureOrFirst(panel->state, D_006F8AA0);
    panel->entries.ids[58] = Layout_findPictureOrFirst(panel->state, D_006F8AB0);
    panel->entries.ids[59] = Layout_findPictureOrFirst(panel->state, D_006F8AC0);
    panel->entries.ids[60] = Layout_findPictureOrFirst(panel->state, D_006F8AD0);
    panel->entries.ids[61] = Layout_findPictureOrFirst(panel->state, D_006F8AE0);
    panel->entries.ids[62] = Layout_findPictureOrFirst(panel->state, D_006F8AF0);
    panel->entries.ids[63] = Layout_findPictureOrFirst(panel->state, D_006F8B00);
    panel->entries.ids[64] = Layout_findPictureOrFirst(panel->state, D_006F8B10);
    panel->entries.ids[65] = Layout_findPictureOrFirst(panel->state, D_006F8B20);
    panel->entries.ids[66] = Layout_findPictureOrFirst(panel->state, D_006F8B30);
    panel->entries.ids[67] = Layout_findPictureOrFirst(panel->state, D_006F8B40);
    panel->entries.ids[68] = Layout_findPictureOrFirst(panel->state, D_006F8B50);
    panel->entries.ids[69] = Layout_findPictureOrFirst(panel->state, D_006F8B60);
    panel->entries.ids[70] = Layout_findPictureOrFirst(panel->state, D_006F8B70);
    panel->entries.ids[71] = Layout_findPictureOrFirst(panel->state, D_006F8B80);
    panel->entries.ids[72] = Layout_findPictureOrFirst(panel->state, D_006F8B90);
    panel->entries.ids[73] = Layout_findPictureOrFirst(panel->state, D_006F8BA0);
    panel->entries.ids[74] = Layout_findPictureOrFirst(panel->state, D_006F8BB0);
    panel->entries.ids[75] = Layout_findPictureOrFirst(panel->state, D_006F8BC0);
    panel->entries.ids[76] = Layout_findPictureOrFirst(panel->state, D_006F8BD0);
    panel->entries.ids[77] = Layout_findPictureOrFirst(panel->state, D_006F8BE0);
    panel->entries.ids[78] = Layout_findPictureOrFirst(panel->state, D_006F8BF0);
    panel->entries.ids[79] = Layout_findPictureOrFirst(panel->state, D_006F8C00);
    panel->entries.ids[80] = Layout_findPictureOrFirst(panel->state, D_006F8C10);
    panel->entries.ids[81] = Layout_findPictureOrFirst(panel->state, D_006F8C20);
    panel->entries.ids[82] = Layout_findPictureOrFirst(panel->state, D_006F8C30);
    panel->entries.ids[83] = Layout_findPictureOrFirst(panel->state, D_006F8C40);
    panel->entries.word4 = 0;
    panel->entries.word0 = 0;
}
