#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
void music_fadeTo(f32, f32);
M2C_UNK cameras_change(s32, s32, f32);
s32 getPlayer(void);
s32 FileReader_load(void **, void *, s32, s32);
s32 FileReader_free(void **, void *);
s32 FileReader_getDefaultAllocator(void **);
void **fileReader(void);
void screenFade_hideBars();
void PackageReader_construct();
void PackageReader_destruct();
void PackageReader_removeResources();
void ***getSceneManager(void);
s32 SceneManager_getFirst();
void spriteLayers_delete();
void StatusEnergy_fadeTo(s32, f32, f32);
void GadgetButtons_fadeTo(s32, f32, f32);
void **playerCamera_findInterface();
s32 playerCamera_find();
typedef struct { s128 v[4]; } Matrix;
Matrix *Matrix_invert(void *, void *);
void Matrix_construct();
typedef float v4sf __attribute__((vector_size(16)));
v4sf *Matrix_multiply();
extern s32 D_006A3318;
extern s32 gadgetButtons_instance;
extern M2C_UNK D_006EFDC0;
extern s128 D_006EFE50;
extern s128 D_006EFE60; /* "force" */
extern M2C_UNK D_006EFE70;

/* Closes the screen of a film shoot: frees the pictures, brings the status displays back, puts the player to the mark
 * 'player_peep' and returns to the normal camera. */
void ConteScreen_close(void *arg0) {
    u8 sp[0x110] __attribute__((aligned(16)));
    void **temp_v0;
    void **var_s0;
    void *var_s1;
    void *var_s2;
    void *var_s4;
    void *var_s5;
    void **temp_v0_2;
    Entity *player;
    void **temp_v0_5;
    Matrix *temp_v0_4;
    void *var_s3;

    var_s1 = (sp + 0x10);
    var_s2 = (sp + 0x50);
    var_s3 = arg0;
    var_s4 = (sp + 0xD0);
    var_s5 = var_s3 + 0x200;
    spriteLayers_delete(0x1E);
    spriteLayers_delete(0x1D);
    temp_v0 = fileReader();
    var_s0 = temp_v0;
    PackageReader_construct(sp, FileReader_load(var_s0, &D_006EFDC0, FileReader_getDefaultAllocator(temp_v0), 0));
    PackageReader_removeResources(sp);
    PackageReader_destruct(sp);
    FileReader_free(var_s0, &D_006EFE70);
    screenFade_hideBars();
    StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.03f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.03f);
    M2C_FIELD(SceneManager_getFirst(getSceneManager()), s64 *, 0x58) = (s64) M2C_FIELD(var_s3, s64 *, 0x10);
    Matrix_construct(var_s1);
    temp_v0_2 = (void **)getPlayer();
    M2C_FIELD(*temp_v0_2, M2C_UNK (**)(void **, s128, void *), 0xC)(temp_v0_2, D_006EFE50, var_s1);
    player = (Entity *)getPlayer();
    var_s0 = player->vtable->query(player, D_006EFE60);
    Matrix_construct(var_s4);
    temp_v0_4 = Matrix_invert(var_s4, var_s1);
    M2C_FIELD(sp, Matrix *, 0x90) = *temp_v0_4;
    Matrix_construct(var_s2);
    Matrix_multiply(var_s2, var_s5, (sp + 0x90));
    M2C_FIELD(*var_s0, void (**)(void **, void *, int), 0)(var_s0, var_s2, 0);
    if (playerCamera_findInterface() != NULL) {
        temp_v0_5 = playerCamera_findInterface();
        M2C_FIELD(*temp_v0_5, void (**)(void **, M2C_UNK), 0x14)(temp_v0_5, 1);
    }
    cameras_change(playerCamera_find(), 0, 0.0f);
    music_fadeTo(1.0f, 0.33f);
}
