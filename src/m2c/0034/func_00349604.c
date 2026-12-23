#include "common.h"
#include "m2c_macros.h"

int func_00350970(void);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_00712108;
extern M2C_UNK D_00712120;
extern s8 D_007420F0;
extern M2C_UNK D_00742100;

void *func_00349604(void) {
    if (D_007420F0 == 0) {
        Octaword_fromText(&D_00742100, &D_00712108);
        Octaword_fromText(&D_00742100 + 8, &D_00712120);
        D_007420F0 = 1;
    }
    return (func_00350970() << 3) + &D_00742100;
}
