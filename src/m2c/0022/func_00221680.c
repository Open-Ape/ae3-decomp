#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006E48B0;
extern s8 D_0073B5F0;
extern s128 D_0073B600;

s128 *func_00221680(void) {
    typedef struct { s128 data[2]; } Pair;
    if (D_0073B5F0 == 0) {
        *(Pair *)&D_0073B600 = *(Pair *)&D_006E48B0;
        D_0073B5F0 = 1;
    }
    return &D_0073B600;
}
