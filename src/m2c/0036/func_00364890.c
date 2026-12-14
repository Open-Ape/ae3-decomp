#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_00364890(Name *name)
{
    volatile Name copy; /* matching device: volatile, the copy is never read */

    copy.b = name->b;
    copy.a = name->a;
}


