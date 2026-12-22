#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
extern M2C_UNK (*D_0063D690)(M2C_UNK **);
extern M2C_UNK (*D_006A5CA0)(M2C_UNK **);
extern M2C_UNK (*D_006A5D98)(M2C_UNK **);
extern M2C_UNK D_006CE560;
extern s8 D_0072C8F0;
extern M2C_UNK D_00771DD0;

M2C_UNK *func_004A06CC(void) {
    typedef struct { s128 data[2]; } Pair;
    if (D_0072C8F0 == 0) {
        *(Pair *)&D_00771DD0 = *(Pair *)&D_006CE560;
        D_0072C8F0 = 1;
    }
    return &D_00771DD0;
}
