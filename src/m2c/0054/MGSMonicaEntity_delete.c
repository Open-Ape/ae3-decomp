#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_remove();
M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_find();
M2C_UNK Octaword_fromText();
M2C_UNK operator_delete();
extern s32 D_00693C80;
extern M2C_UNK **D_00693C84;
extern s32 D_00693C88;
extern s32 D_00693C8C;
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSMonicaEntity_vtable;
extern M2C_UNK D_006FB810;

void MGSMonicaEntity_delete(M2C_UNK **arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s3;
    M2C_UNK **var_s1;
    s32 temp_s0;

    *arg0 = &MGSMonicaEntity_vtable;
    var_s1 = D_00693C84;
    if (D_00693C84 != NULL) {
        do {
            temp_s3 = M2C_FIELD(var_s1, M2C_UNK ***, 0xE0);
            if (var_s1 != NULL) {
                if (M2C_FIELD(var_s1, s32 *, 0xC8) != 0) {
                    temp_s0 = getSceneManager();
                    Octaword_fromText(sp, &D_006FB810);
                    Scene_deleteModel(SceneManager_find(temp_s0, sp), M2C_FIELD(var_s1, s32 *, 0xC8));
                }
                EffectHandle_remove((u8 *)var_s1 + 0x40);
                operator_delete(var_s1);
            }
            var_s1 = temp_s3;
        } while (temp_s3 != NULL);
    }
    D_00693C80 = 0;
    D_00693C84 = NULL;
    D_00693C88 = 0;
    D_00693C8C = 0;
    *arg0 = &Entity_vtable;
    operator_delete(arg0);
}
