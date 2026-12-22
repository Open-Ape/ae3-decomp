#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006E48D0;
extern s8 D_0073B620;
extern M2C_UNK D_0073B630;

M2C_UNK *func_00221728(void) {
    typedef struct { s128 data[2]; } Pair;
    if (D_0073B620 == 0) {
        *(Pair *)&D_0073B630 = *(Pair *)&D_006E48D0;
        D_0073B620 = 1;
    }
    return &D_0073B630;
}
