#include "common.h"
#include "m2c_macros.h"

M2C_UNK StageCommand_construct(M2C_UNK *);
extern s8 D_0072D3C8;
extern M2C_UNK D_00772030;

M2C_UNK *StageCommand_current(void) {
    if (D_0072D3C8 == 0) {
        StageCommand_construct(&D_00772030);
        D_0072D3C8 = 1;
    }
    return &D_00772030;
}
