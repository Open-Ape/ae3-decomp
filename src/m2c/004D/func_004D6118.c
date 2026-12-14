#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_004D6118(Name *name)
{
    Name zero;
    zero.a = 0;
    zero.b = 0;
    *name = zero;
}
