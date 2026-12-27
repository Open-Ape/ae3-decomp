#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryCard_construct(M2C_UNK *);
M2C_UNK MemoryCard_forgetCard(M2C_UNK *);
extern s8 D_0072C798;
extern M2C_UNK D_00771530;

/* Makes the memory card reader forget the card it knows, so that the next look counts as a new one. */
void FilmSave_forgetCard(void) {
    if (D_0072C798 == 0) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
    MemoryCard_forgetCard(&D_00771530);
}
