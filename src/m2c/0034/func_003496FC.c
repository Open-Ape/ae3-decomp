#include "common.h"
#include "m2c_macros.h"

int func_00350970(void);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_00712168;
extern M2C_UNK D_00712180;
extern s8 D_00742190;
extern M2C_UNK D_007421A0;

void *func_003496FC(void) {
    if (D_00742190 == 0) {
        Octaword_fromText(&D_007421A0, &D_00712168);
        Octaword_fromText(&D_007421A0 + 8, &D_00712180);
        D_00742190 = 1;
    }
    return (func_00350970() << 3) + &D_007421A0;
}
