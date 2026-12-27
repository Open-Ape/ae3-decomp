#include "common.h"
#include "m2c_macros.h"

void *PlaceholderTable_find();
void *Matrix_fromQuaternion();
M2C_UNK Matrix_construct();
extern s32 stagePlaceholders;

/* Takes position, rotation and size of a region from the placeholder of that name in the stage and notes whether there
 * is one. */
void SubCameraEntityArea_construct(void *arg0, void *arg1) {
    s8 *var_s1;
    void *temp_v0;
    void *var_s0;
    void *var_s2;

    var_s1 = arg0 + 0x10;
    var_s2 = arg0;
    var_s0 = arg1;
    Matrix_construct(var_s1);
    temp_v0 = PlaceholderTable_find(stagePlaceholders, var_s0);
    var_s0 = temp_v0;
    if (temp_v0 != NULL) {
        Matrix_fromQuaternion(var_s1, M2C_FIELD(temp_v0, s128 *, 0x30));
        {
        s128 t = M2C_FIELD(var_s0, s128 *, 0x20);
        M2C_FIELD(var_s2, s8 *, 0) = 1;
        M2C_FIELD(var_s2, s128 *, 0x40) = t;
        }
        M2C_FIELD(var_s2, s128 *, 0x50) = (s128) M2C_FIELD(var_s0, s128 *, 0x40);
    } else {
        M2C_FIELD(var_s2, s8 *, 0) = 0;
    }
}
