#include "quadword_pair.h"

extern const QuadwordPair D_006FA750;
extern s32 D_00693A4C;
void func_002C4888(s128, QuadwordPair, s32, s32);

void func_002C4B80(s128 position) {
    if (!(D_00693A4C & 1)) {
        func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA750), 5, 0);
    }
}
