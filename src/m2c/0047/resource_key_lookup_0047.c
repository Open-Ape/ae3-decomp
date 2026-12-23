#include "quadword_pair.h"

extern const u8 D_006C0890[];
s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
extern const QuadwordPair D_006C0870;
void *func_001CEBC4(void *, QuadwordPair);

void *boss_Specter_virtual_54(void) {
    QuadwordPair key = D_006C0870;
    void *table = func_00246F88(D_006C0890, func_001CEC08());
    return func_001CEBC4(table, key);
}
