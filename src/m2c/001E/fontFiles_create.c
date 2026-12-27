#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new(M2C_UNK);
M2C_UNK FontFiles_construct(M2C_UNK *);
extern M2C_UNK *D_0063F968;

/* Makes the object with the names of the font files for the chosen language, at the start. */
void fontFiles_create(void) {
    M2C_UNK *temp_v0;

#ifdef VERSION_SCPS_15096
    temp_v0 = operator_new(0x2C);
#else
    temp_v0 = operator_new(0x3C);
#endif
    FontFiles_construct(temp_v0);
    D_0063F968 = temp_v0;
}
