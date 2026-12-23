#include "quadword_pair.h"

extern const u8 D_006C3740[];
s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
extern const QuadwordPair D_006C3720;
void *func_001CEBC4(void *, QuadwordPair);

void *boss_Yellow_virtual_40(void) {
    QuadwordPair key = D_006C3720;
    void *table = func_00246F88(D_006C3740, func_001CEC08());
    return func_001CEBC4(table, key);
}
