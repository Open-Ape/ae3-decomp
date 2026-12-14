#include "quadword_pair.h"

s32 func_001CEC08(void);
s32 func_00246F88(const void *, s32);
s32 func_001CEBC4(u8 **, QuadwordPair);
s32 func_001CEBA0(void **, s32);
extern const u8 D_00717740[];

s32 func_005D1F5C(void *self, const QuadwordPair *source) {
    s32 table = func_00246F88(D_00717740, func_001CEC08());
    s32 result = func_001CEBC4((u8 **)table, COPY_QUADWORD_PAIR(*source));
    if (result != 0) {
        return result;
    }
    return func_001CEBA0((void **)table, 0);
}
