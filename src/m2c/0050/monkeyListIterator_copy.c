#include "common.h"

typedef struct { s32 a, b, c, d; } S16;
void monkeyListIterator_copy(S16 *arg0, S16 *arg1) {
    s32 a = arg1->a;
    s32 b = arg1->b;
    s32 c = arg1->c;
    s32 d = arg1->d;
    arg0->a = a;
    arg0->b = b;
    arg0->c = c;
    arg0->d = d;
}
