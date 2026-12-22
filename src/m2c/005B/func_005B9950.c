#include "common.h"

typedef struct {
    void *a;
    s32 b;
} Pair005B9950;

void *func_005B9950(s32 arg0, Pair005B9950 *arg1, s32 *arg2) {
    void *v;

    *arg2 = arg1->b;
    v = arg1->a;
    arg1->a = 0;
    arg1->b = 0;
    return v;
}
