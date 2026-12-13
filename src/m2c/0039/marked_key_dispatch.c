#include "quadword_pair.h"

extern const QuadwordPair D_0071F540;
void *func_00362178(QuadwordPair);
extern const QuadwordPair D_0071F560;
extern const QuadwordPair D_0071F580;
extern const QuadwordPair D_0071F5A0;

void func_0039F874(u8 *object) {
    object[0x992] = 1;
    func_00362178(COPY_QUADWORD_PAIR(D_0071F540));
}

void func_0039F8B0(u8 *object) {
    object[0x992] = 1;
    func_00362178(COPY_QUADWORD_PAIR(D_0071F560));
}

void func_0039F8EC(u8 *object) {
    object[0x992] = 1;
    func_00362178(COPY_QUADWORD_PAIR(D_0071F580));
}

void func_0039F928(u8 *object) {
    object[0x992] = 1;
    func_00362178(COPY_QUADWORD_PAIR(D_0071F5A0));
}
