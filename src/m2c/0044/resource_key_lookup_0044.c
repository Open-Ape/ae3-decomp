#include "quadword_pair.h"

extern const u8 D_006B9200[];
s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
extern const QuadwordPair D_006B91E0;
void *func_001CEBC4(void *, QuadwordPair);
extern const QuadwordPair D_006B9620;

void *func_00445428(void) {
    QuadwordPair key = D_006B91E0;
    void *table = func_00246F88(D_006B9200, func_001CEC08());
    return func_001CEBC4(table, key);
}

void *boss_Blue2_virtual_4C(void) {
    QuadwordPair key = D_006B9620;
    void *table = func_00246F88(D_006B9200, func_001CEC08());
    return func_001CEBC4(table, key);
}
