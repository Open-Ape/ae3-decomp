#include "quadword_pair.h"

extern const u8 D_006F2E70[];
s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
void *func_001CEBC4(void *, QuadwordPair);

void *func_0029C9BC(const QuadwordPair *source) {
    void *table = func_00246F88(D_006F2E70, func_001CEC08());
    return func_001CEBC4(table, COPY_QUADWORD_PAIR(*source));
}
