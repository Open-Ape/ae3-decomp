#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_construct(void *, M2C_UNK *);
void *operator_new(M2C_UNK);
extern M2C_UNK D_006C52A0;

/* Loads the pictures of the studio and its screens, unless they are loaded already. */
void CinemaFiles_openStudio(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        temp_v0 = operator_new(0x40);
        PackDirectory_construct(temp_v0, &D_006C52A0);
        M2C_FIELD(arg0, void **, 8) = temp_v0;
        M2C_FIELD(arg0, u8 *, 1) = 1U;
    }
}
