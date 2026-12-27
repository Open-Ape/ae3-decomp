#include "common.h"
#include "m2c_macros.h"

M2C_UNK vector_insert_Camera();
extern M2C_UNK D_00647A78;

/* Puts a camera at the end of the list of all cameras; from then on it is updated each frame and can be found by name. */
void cameras_add(s32 arg0) {
    void *list = &D_00647A78;
    if (M2C_FIELD(list, s32 **, 4) != M2C_FIELD(list, s32 *, 8)) {
        if (M2C_FIELD(list, s32 **, 4) != NULL) {
            *M2C_FIELD(list, s32 **, 4) = arg0;
        }
        M2C_FIELD(list, s32 **, 4) = (s32 *) (M2C_FIELD(list, s32 **, 4) + 1);
    } else {
        vector_insert_Camera(&D_00647A78, M2C_FIELD(list, s32 **, 4), &arg0);
    }
}
