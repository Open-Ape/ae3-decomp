#include "common.h"

struct Vec {
    int *first, *last, *limit;
};
extern "C" {
extern int D_00699820;
extern Vec D_00745098;
void func_005D1090(Vec *, int *, const int &);

void func_00372E10(int value)
{
    ++D_00699820;
    Vec &v = D_00745098;
    if (v.last != v.limit) {
        if (v.last)
            *v.last = value;
        ++v.last;
    } else {
        func_005D1090(&v, v.last, value);
    }
}
}
