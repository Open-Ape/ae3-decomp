#include "quadword_pair.h"
#include "m2c_macros.h"

extern QuadwordPair D_006E3500;
M2C_UNK **func_0021AEC0(void *, s32, s32);

M2C_UNK **func_0021AF24(void) {
    QuadwordPair key = D_006E3500;
    return func_0021AEC0(&key, 0, 0);
}
