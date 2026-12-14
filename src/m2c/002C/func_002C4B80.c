#include "common.h"

typedef struct {
    u128 a, b;
} Pair;

extern Pair D_006FA750;
extern s32 D_00693A4C;
void func_002C4888(void *, Pair *, s32, s32);

void func_002C4B80(void *self) {
    if (!(D_00693A4C & 1)) {
        Pair p = D_006FA750;
        func_002C4888(self, &p, 5, 0);
    }
}
