#include "common.h"
#include "m2c_macros.h"
void spriteLayers_delete();
void tree_eraseSubtree_NamedData();
extern s32 D_0069999C;
extern M2C_UNK D_006999A8;

/* Counts one guide less and drops the loaded layouts and the sprite layer with the last one; called when a guide is
 * removed. */
void guide_releaseLayouts(void) {
    M2C_UNK *var_s0;
    s32 temp_t7;

    temp_t7 = D_0069999C - 1;
    D_0069999C = temp_t7;
    if (temp_t7 == 0) {
        var_s0 = &D_006999A8;

        if (M2C_FIELD(var_s0, s32 *, 4) != 0) {
            tree_eraseSubtree_NamedData(var_s0, M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), s32 *, 4));
            M2C_FIELD(var_s0, s32 *, 4) = 0;
            M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), void **, 8) = (void *) M2C_FIELD(&D_006999A8, void **, 0);
            M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), void **, 4) = 0;
            M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), void **, 0xC) = (void *) M2C_FIELD(&D_006999A8, void **, 0);
        }
        spriteLayers_delete(0xD);
    }
}
