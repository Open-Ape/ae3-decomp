#include "common.h"
#include "m2c_macros.h"

void *PlaceholderTable_find();
void *Matrix_fromQuaternion();
M2C_UNK Matrix_construct();
extern s32 stagePlaceholders;

/* Takes position, rotation and size of a region from the placeholder of that name; this copy is not used. */
void SubCameraEntityArea_construct_base(void *arg0, void *arg1) {
    void *s1 = (u8 *)arg0 + 0x10;
    void *v;

    Matrix_construct(s1);
    v = PlaceholderTable_find(stagePlaceholders, arg1);
    if (v != NULL) {
        s128 t;
        Matrix_fromQuaternion(s1, M2C_FIELD(v, s128 *, 0x30));
        t = M2C_FIELD(v, s128 *, 0x20);
        M2C_FIELD(arg0, s8 *, 0) = 1;
        M2C_FIELD(arg0, s128 *, 0x40) = t;
        M2C_FIELD(arg0, s128 *, 0x50) = M2C_FIELD(v, s128 *, 0x40);
    } else {
        M2C_FIELD(arg0, s8 *, 0) = 0;
    }
}
