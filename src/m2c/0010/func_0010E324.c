#include "common.h"

typedef struct { s32 *arr; } S;
void func_0015DCF4(s32 *);

void func_0010E324(S *s, s32 i) {
    func_0015DCF4(s->arr + i);
}
