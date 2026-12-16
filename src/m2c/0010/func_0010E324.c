#include "common.h"

typedef struct { s32 *arr; } S;
s32 func_0015DCF4(s32 *);

s32 func_0010E324(S *s, s32 i) {
    return func_0015DCF4(s->arr + i);
}
