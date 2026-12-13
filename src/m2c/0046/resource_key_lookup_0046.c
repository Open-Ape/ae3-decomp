#include "quadword_pair.h"

extern const u8 D_006BDAC0[];
s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
extern const QuadwordPair D_006BDAA0;
void *func_001CEBC4(void *, QuadwordPair);
extern const u8 D_006BF100[];
extern const QuadwordPair D_006BF0E0;

void *func_00464A60(void) {
    QuadwordPair key = D_006BDAA0;
    void *table = func_00246F88(D_006BDAC0, func_001CEC08());
    return func_001CEBC4(table, key);
}

void *func_0046F7B8(void) {
    QuadwordPair key = D_006BF0E0;
    void *table = func_00246F88(D_006BF100, func_001CEC08());
    return func_001CEBC4(table, key);
}
