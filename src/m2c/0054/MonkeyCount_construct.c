#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_visitPictures();
void Layout_setFile(void *, s32);
M2C_UNK Layout_createSprites();
M2C_UNK Layout_clearFlags();
M2C_UNK Layout_setTextureMode();
s32 Layout_findPictureOrFirst();
void Layout_insetPictureTexture(void *, s32, f32, f32, f32, f32);
s32 LayoutFinder_find();
void **operator_new();
extern void **boss_cutinLoader;
extern M2C_UNK D_006F8650;
extern M2C_UNK D_006F8660;
extern M2C_UNK D_006F8C58;
extern void *D_006F8C60;
extern void *D_006F8C70;
extern void *D_006F8C78;
extern void *D_006F8C80;
extern void *D_006F8C88;
extern void *D_006F8C90;
extern void *D_006F8C98;
extern void *D_006F8CA0;
extern void *D_006F8CA8;

/* Loads the display of caught and existing monkeys for the travel station, finds its digits and sets its parts aside
 * for sliding in. */
void MonkeyCount_construct(void *arg0) {
    f32 var_f20;
    s32 i;
    s32 *p;

    p = (s32 *)operator_new(0x1C);
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    M2C_FIELD(arg0, s32 **, 0) = p;
    if (boss_cutinLoader != NULL) {
        goto block_2;
    }
    boss_cutinLoader = operator_new(1);
block_2:
    {
        s32 r;
        void *a = boss_cutinLoader;
        var_f20 = 1.0f;
        r = LayoutFinder_find(a, &D_006F8C58, &D_006F8650, &D_006F8660);
        Layout_setFile(p, r);
    }
    Layout_createSprites(p, 0xF);
    Layout_clearFlags(M2C_FIELD(arg0, void ***, 0), 0xC);
    Layout_setTextureMode(M2C_FIELD(arg0, void ***, 0), 5);
    Layout_visitPictures(M2C_FIELD(arg0, void ***, 0));
    M2C_FIELD(arg0, f32 *, 4) = M2C_FIELD(*M2C_FIELD(arg0, void ***, 0), f32 *, 8) - var_f20;
    M2C_FIELD(arg0, f32 *, 8) = 0.0f;
    M2C_FIELD(arg0, s32 *, 0x24) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C60);
    M2C_FIELD(arg0, s32 *, 0x28) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C70);
    M2C_FIELD(arg0, s32 *, 0x2C) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C78);
    M2C_FIELD(arg0, s32 *, 0x30) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C80);
    M2C_FIELD(arg0, s32 *, 0x34) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C88);
    M2C_FIELD(arg0, s32 *, 0x38) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C90);
    M2C_FIELD(arg0, s32 *, 0x3C) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C98);
    M2C_FIELD(arg0, s32 *, 0x40) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CA0);
    M2C_FIELD(arg0, s32 *, 0x44) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8CA8);
    Layout_insetPictureTexture(M2C_FIELD(arg0, void ***, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, void ***, 0), &D_006F8C60), 0.0f, var_f20, 0.0f, 0.0f);
    i = 0;
loop_3:
    {
        f32 fi = (f32) i;
        void *t = arg0 + (i * 4);
        i += 1;
        M2C_FIELD(t, f32 *, 0xC) = (f32) ((fi * 0.1f) + 0.54f);
    }
    if (i < 6) {
        goto loop_3;
    }
    M2C_FIELD(arg0, s8 *, 0x48) = 0;
}
