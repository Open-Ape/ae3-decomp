#include "common.h"

typedef struct { s128 a, b; } S32B;
extern S32B D_0063F990;

void *func_001EE8C0(void *arg0) {
    *(S32B *)arg0 = D_0063F990;
    return arg0;
}
