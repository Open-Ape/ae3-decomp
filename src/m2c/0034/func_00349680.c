#include "common.h"
#include "m2c_macros.h"

int func_00350970(void);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_00712138;
extern M2C_UNK D_00712150;
extern s8 D_00742140;
extern M2C_UNK D_00742150;

void *func_00349680(void) {
    if (D_00742140 == 0) {
        Octaword_fromText(&D_00742150, &D_00712138);
        Octaword_fromText(&D_00742150 + 8, &D_00712150);
        D_00742140 = 1;
    }
    return (func_00350970() << 3) + &D_00742150;
}
