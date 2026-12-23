#include "quadword_pair.h"

extern const u8 D_006BDAC0[];
s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
extern const QuadwordPair D_006BDAA0;
void *func_001CEBC4(void *, QuadwordPair);
extern const u8 D_006BF100[];
extern const QuadwordPair D_006BF0E0;

void *boss_Pink_virtual_5C(void) {
    QuadwordPair key = D_006BDAA0;
    void *table = func_00246F88(D_006BDAC0, func_001CEC08());
    return func_001CEBC4(table, key);
}

void *boss_Red_virtual_64(void) {
    QuadwordPair key = D_006BF0E0;
    void *table = func_00246F88(D_006BF100, func_001CEC08());
    return func_001CEBC4(table, key);
}
