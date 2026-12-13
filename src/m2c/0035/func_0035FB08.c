#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_001BB508(s32, QuadwordPair);
extern void *D_00697F10;

void func_0035FB08(s32 arg0, void *arg1) {
    func_001BB508(M2C_FIELD(D_00697F10, s32 *, 0x18), COPY_QUADWORD_PAIR(*(const QuadwordPair *)arg1));
}
