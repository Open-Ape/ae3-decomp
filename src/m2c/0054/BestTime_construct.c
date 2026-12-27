#include "common.h"
#include "m2c_macros.h"

void *_Znwj(unsigned);
extern void *boss_cutinLoader;
extern s32 D_006F8650;
extern s32 D_006F8660;
extern s32 D_006F8CC0;
extern s32 D_006F8CC8;
extern s32 D_006F8CD0;
extern s32 D_006F8CD8;
extern s32 D_006F8CE0;
extern s32 D_006F8CE8;
extern s32 D_006F8CF0;
extern s32 D_006F8CF8;
extern s32 D_006F8D00;
extern s32 D_006F8D08;
extern s32 D_006F8D10;
void Layout_visitPictures();
void Layout_setFile();
void Layout_createSprites();
void Layout_clearFlags();
void Layout_setTextureMode();
s32 Layout_findPictureOrFirst();
s32 LayoutFinder_find();

/* Loads the display of the best time for the travel station, finds its digits and cup and sets its ten parts aside for
 * sliding in. */
void BestTime_construct(void *arg0)
{
    f32 *var_t6;
    f32 temp_f1;
    s32 temp_v0_2;
    s32 var_t5;
    s32 *temp_v0;

    temp_v0 = (s32 *)_Znwj(0x1C);
    temp_v0[0] = 0;
    temp_v0[2] = 0;
    temp_v0[1] = 0;
    temp_v0[3] = 0;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    M2C_FIELD(arg0, s32 **, 0) = temp_v0;
    if (boss_cutinLoader != NULL)
        goto loaded1;
    boss_cutinLoader = _Znwj(1);
loaded1:
    {
        s32 r;
        void *a = boss_cutinLoader;
        r = LayoutFinder_find(a, &D_006F8CC0, &D_006F8650, &D_006F8660);
        Layout_setFile(temp_v0, r);
    }
    Layout_createSprites(temp_v0, 0xF);
    Layout_clearFlags(M2C_FIELD(arg0, void ***, 0), 0xC);
    Layout_setTextureMode(M2C_FIELD(arg0, void ***, 0), 5);
    Layout_visitPictures(M2C_FIELD(arg0, void ***, 0));
    var_t5 = 0;
    var_t6 = arg0 + 0x30;
    do {
        temp_f1 = (f32)var_t5;
        var_t5 += 1;
        *var_t6 = (temp_f1 * 0.1f) + 0.7f;
        var_t6 += 1;
    } while (var_t5 < 0xA);
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, f32 *, 4) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x5C) = 1.0f;
    M2C_FIELD(arg0, s32 *, 8) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CC8);
    M2C_FIELD(arg0, s32 *, 0xC) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CD0);
    M2C_FIELD(arg0, s32 *, 0x10) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CD8);
    M2C_FIELD(arg0, s32 *, 0x14) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CE0);
    M2C_FIELD(arg0, s32 *, 0x18) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CE8);
    M2C_FIELD(arg0, s32 *, 0x1C) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CF0);
    M2C_FIELD(arg0, s32 *, 0x20) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CF8);
    M2C_FIELD(arg0, s32 *, 0x24) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8D00);
    M2C_FIELD(arg0, s32 *, 0x28) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8D08);
    temp_v0_2 = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8D10);
    M2C_FIELD(arg0, f32 *, 0x5C) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x2C) = temp_v0_2;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
}
