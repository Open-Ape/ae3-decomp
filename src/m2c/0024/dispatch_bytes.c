#include "common.h"

extern int func_002452CC(void *, u128, f32, void *, unsigned char, unsigned char);
extern int func_002455AC(void *, u128, u128, void *, unsigned char, void *, unsigned char);

int func_002446E4(void **object, u128 a, f32 radius, void *b, unsigned char c, int unused, unsigned char d) {
    return func_002452CC(*object, a, radius, b, c, d);
}

int func_00244708(void **object, u128 a, u128 b, void *c, unsigned char d, void *e, unsigned char f) {
    return func_002455AC(*object, a, b, c, d, e, f);
}
