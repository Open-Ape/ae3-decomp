#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern s128 D_00741800[];

void func_002EB360(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_00741800[0] = 0;
        D_00741800[1] = 0;
    }
}
