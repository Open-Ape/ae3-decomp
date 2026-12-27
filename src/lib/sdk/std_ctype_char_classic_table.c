#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F80)(s32);
extern M2C_UNK _ctype_;

M2C_UNK *std_ctype_char_classic_table(void) {
    return &_ctype_;
}
