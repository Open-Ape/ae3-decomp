#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_00716A00;
extern M2C_UNK D_00716A18;
extern M2C_UNK D_00745050;
extern M2C_UNK D_00745070;

/* Sets the names of the two moving models of the toggle switch, which ButtonEntity_construct uses. */
void button_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        Octaword_fromText(&D_00745050, &D_00716A00);
        Octaword_fromText(&D_00745070, &D_00716A18);
    }
}
