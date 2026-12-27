#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK genieSongs_construct(M2C_UNK **);
extern M2C_UNK **D_006981AC;

/* Makes the empty list of the four songs for the genie's dance when the sound system starts, and once more at the end
 * of its shutdown. */
void genieSongs_create(void) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x18);
    genieSongs_construct(temp_v0);
    D_006981AC = temp_v0;
}
