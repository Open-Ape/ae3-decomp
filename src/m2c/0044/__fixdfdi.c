#include "common.h"

u64 __fixunsdfdi(double);

s64 __fixdfdi(double a) {
    if (a < 0)
        return -__fixunsdfdi(-a);
    return __fixunsdfdi(a);
}
