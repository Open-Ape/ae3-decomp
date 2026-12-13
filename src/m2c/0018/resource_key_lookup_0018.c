#include "quadword_pair.h"

extern const u8 D_006CFD30[];
s32 func_001CB548(void);
void *func_00246F88(const void *, s32);
void *func_001CB504(void *, QuadwordPair);
extern const u8 D_006D0850[];
s32 func_001C92E8(void);
void *func_001C92A4(void *, QuadwordPair);

void *func_00181858(const QuadwordPair *source) {
    void *table = func_00246F88(D_006CFD30, func_001CB548());
    return func_001CB504(table, COPY_QUADWORD_PAIR(*source));
}

void *func_0018A09C(const QuadwordPair *source) {
    void *table = func_00246F88(D_006D0850, func_001C92E8());
    return func_001C92A4(table, COPY_QUADWORD_PAIR(*source));
}
