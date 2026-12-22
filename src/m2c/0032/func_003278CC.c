#include "common.h"

typedef struct {
    f32 size;
    f32 alpha;
    s32 count;
    _Bool a, b, c, d;
    void *table;
} Style;

extern u8 D_0070A968[];
void *func_00327868(void *, Style *, u8);

void *func_003278CC(void *self, u8 flag) {
    Style s;
    s.size = 150.0f;
    s.alpha = 0.8f;
    s.count = 8;
    s.a = 1;
    s.b = 1;
    s.c = 1;
    s.d = 1;
    s.table = D_0070A968;
    return func_00327868(self, &s, flag);
}
