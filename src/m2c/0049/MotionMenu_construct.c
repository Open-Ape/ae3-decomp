#include "common.h"
#include "m2c_macros.h"

M2C_UNK spriteLayers_create();
M2C_UNK Layout_visitPictures();
void Layout_setFile(void *, s32);
M2C_UNK Layout_createSprites();
M2C_UNK Layout_clearFlags();
s32 Layout_findPictureOrFirst();
s32 LayoutFinder_find();
void *operator_new();
extern void *boss_cutinLoader;
extern M2C_UNK D_006CA550;
extern M2C_UNK D_006CA568;
extern M2C_UNK D_006CA570;
extern M2C_UNK D_006CA580;
extern M2C_UNK D_006CA590;
extern M2C_UNK D_006CA5A0;
extern M2C_UNK D_006CA5A8;
extern M2C_UNK D_006CA5B0;
extern M2C_UNK D_006CA5B8;
extern M2C_UNK D_006CA5C0;
extern M2C_UNK D_006CA5C8;
extern M2C_UNK D_006CA5D0;

/* Builds the menu with which a monkey gets its next walk or motion: loads the layout and clears choice, page, row and
 * texts. */
void MotionMenu_construct(void *arg0) {
    s32 *var_t6;
    s32 var_t5;
    s32 *temp_v0;

    var_t5 = 5;
    var_t6 = arg0 + 0x3C;
    do {
        *var_t6 = 0;
        var_t5 -= 1;
        var_t6 += 1;
    } while (var_t5 != -1);
    spriteLayers_create(0x11, 0x10, 0);
    temp_v0 = operator_new(0x1C);
    temp_v0[0] = 0;
    temp_v0[2] = 0;
    temp_v0[1] = 0;
    temp_v0[3] = 0;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    *(s32 **)arg0 = temp_v0;
    if (boss_cutinLoader == NULL) {
        boss_cutinLoader = operator_new(1);
    }
    Layout_setFile(temp_v0, LayoutFinder_find(boss_cutinLoader, &D_006CA570, &D_006CA550, &D_006CA568));
    Layout_createSprites(temp_v0, 0x11);
    Layout_clearFlags(M2C_FIELD(arg0, void **, 0), 0xC);
    Layout_visitPictures(M2C_FIELD(arg0, void **, 0));
    M2C_FIELD(arg0, s32 *, 0xC) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5A0);
    M2C_FIELD(arg0, s32 *, 0x10) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5A8);
    M2C_FIELD(arg0, s32 *, 0x14) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5B0);
    M2C_FIELD(arg0, s32 *, 4) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5B8);
    M2C_FIELD(arg0, s32 *, 8) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5C0);
    M2C_FIELD(arg0, s32 *, 0x18) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5C8);
    M2C_FIELD(arg0, s32 *, 0x1C) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA580);
    M2C_FIELD(arg0, s32 *, 0x20) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA590);
    M2C_FIELD(arg0, s32 *, 0x24) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA580);
    M2C_FIELD(arg0, s32 *, 0x28) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA590);
    M2C_FIELD(arg0, s32 *, 0x2C) = Layout_findPictureOrFirst(M2C_FIELD(arg0, void **, 0), &D_006CA5D0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
}
