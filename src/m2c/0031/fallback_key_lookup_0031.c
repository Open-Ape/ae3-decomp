#include "quadword_pair.h"

s32 func_001CEC08(void);
void *func_00246F88(const void *, s32);
void *func_001CEBC4(void *, QuadwordPair);
void *func_001CEBA0(void *, s32);
extern const u8 D_00708A98[];
s32 func_001CE1D0(void);
void *func_001CE18C(void *, QuadwordPair);
void *func_001CE168(void *, s32);
extern const u8 D_00708AB0[];
s32 func_001CC460(void);
void *func_001CC41C(void *, QuadwordPair);
void *func_001CC3F8(void *, s32);
extern const u8 D_00708AC8[];
s32 func_001CCBD4(void);
void *func_001CCB90(void *, QuadwordPair);
void *func_001CCB70(void *, s32);
extern const u8 D_00708AE0[];
s32 func_001CD354(void);
void *func_001CD310(void *, QuadwordPair);
void *func_001CD2EC(void *, s32);
extern const u8 D_00708AF8[];
s32 func_001CDA9C(void);
void *func_001CDA58(void *, QuadwordPair);
void *func_001CDA38(void *, s32);
extern const u8 D_00708B10[];
s32 func_001D01E8(void);
void *func_001D01A4(void *, QuadwordPair);
void *func_001D0184(void *, s32);
extern const u8 D_00708B20[];

void *func_003177D0(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708A98, func_001CEC08());
    void *result = func_001CEBC4(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001CEBA0(table, 0);
}

void *func_0031784C(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708AB0, func_001CE1D0());
    void *result = func_001CE18C(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001CE168(table, 0);
}

void *func_003178C8(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708AC8, func_001CC460());
    void *result = func_001CC41C(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001CC3F8(table, 0);
}

void *func_00317944(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708AE0, func_001CCBD4());
    void *result = func_001CCB90(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001CCB70(table, 0);
}

void *func_003179C0(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708AF8, func_001CD354());
    void *result = func_001CD310(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001CD2EC(table, 0);
}

void *func_00317A3C(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708B10, func_001CDA9C());
    void *result = func_001CDA58(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001CDA38(table, 0);
}

void *func_00317AB8(const QuadwordPair *source) {
    void *table = func_00246F88(D_00708B20, func_001D01E8());
    void *result = func_001D01A4(table, COPY_QUADWORD_PAIR(*source));
    if (result != NULL) {
        return result;
    }
    return func_001D0184(table, 0);
}
