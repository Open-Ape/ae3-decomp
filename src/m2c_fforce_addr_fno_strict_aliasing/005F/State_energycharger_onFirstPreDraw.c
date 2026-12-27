/* matching device: -Os -G0 -fforce-addr -fno-strict-aliasing preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void Animator_setMotionByName();
f32 Animator_getLength();
s32 Model_setMatrix();
void *Scene_createModel();
void *** getSceneManager();
s32 SceneManager_find();
void Octaword_fromText();
void *EntityTransform_makeMatrix();
extern M2C_UNK D_0071B078;
extern M2C_UNK D_0071B3E0;
extern M2C_UNK D_0071B3F0;

void State_energycharger_onFirstPreDraw(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void ***temp_s0;
    s32 temp_s0_2;
    void ***temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s2;
    void *temp_s4;
    void *temp_s4_2;

    temp_s4 = EntityTransform_makeMatrix(M2C_FIELD(arg0, s32 *, 0x14) + 0x660);
    temp_s0 = getSceneManager();
    Octaword_fromText(sp, &D_0071B078);
    temp_s0_2 = SceneManager_find(temp_s0, sp);
    Octaword_fromText((sp + 0x20), &D_0071B3E0);
    M2C_FIELD(arg0, void **, 0x44) = Scene_createModel(temp_s0_2, (sp + 0x20), temp_s4, 0);
    Model_setMatrix(M2C_FIELD(arg0, void **, 0x44), EntityTransform_makeMatrix(M2C_FIELD(arg0, s32 *, 0x14) + 0x660));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), _Bool *, 0x32) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), _Bool *, 0x30) = 0;
    temp_s4_2 = EntityTransform_makeMatrix(M2C_FIELD(arg0, s32 *, 0x14) + 0x660);
    temp_s0_3 = getSceneManager();
    Octaword_fromText((sp + 0x20), &D_0071B078);
    temp_s2 = SceneManager_find(temp_s0_3, (sp + 0x20));
    Octaword_fromText(sp, &D_0071B3F0);
    M2C_FIELD(arg0, void **, 0x48) = Scene_createModel(temp_s2, sp, temp_s4_2, 0);
    Model_setMatrix(M2C_FIELD(arg0, void **, 0x48), EntityTransform_makeMatrix(M2C_FIELD(arg0, s32 *, 0x14) + 0x660));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), _Bool *, 0x32) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), _Bool *, 0x30) = 0;
    temp_s0_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s32 *, 0xFC);
    Octaword_fromText((sp + 0x20), &D_0071B3F0);
    Animator_setMotionByName(temp_s0_4, (sp + 0x20));
    M2C_FIELD(arg0, f32 *, 0x50) = Animator_getLength(temp_s0_4, 0);
}
