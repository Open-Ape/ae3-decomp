#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_0027679C(s32, QuadwordPair);

void func_00118754(s32 arg0, s32 arg1, void *arg2) {
    func_0027679C(M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC), COPY_QUADWORD_PAIR(*(const QuadwordPair *)arg2));
}
