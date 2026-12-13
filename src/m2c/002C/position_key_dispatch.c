#include "quadword_pair.h"

extern const QuadwordPair D_006FA6D0;
void func_002C4888(s128, QuadwordPair, s32, s32);
extern const QuadwordPair D_006FA6F0;
extern const QuadwordPair D_006FA710;
extern const QuadwordPair D_006FA730;
extern const QuadwordPair D_006FA770;
extern const QuadwordPair D_006FA790;
extern const QuadwordPair D_006FA7B0;
extern const QuadwordPair D_006FA7D0;

void func_002C4A90(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA6D0), 1, 0);
}

void func_002C4ACC(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA6F0), 2, 0);
}

void func_002C4B08(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA710), 3, 0);
}

void func_002C4B44(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA730), 4, 0);
}

void func_002C4BD0(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA770), 1, 1);
}

void func_002C4C0C(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA790), 2, 1);
}

void func_002C4C48(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA7B0), 3, 1);
}

void func_002C4C84(s128 position) {
    func_002C4888(position, COPY_QUADWORD_PAIR(D_006FA7D0), 4, 1);
}
